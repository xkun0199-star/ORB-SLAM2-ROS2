#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <sensor_msgs/image_encodings.hpp>
#include <cv_bridge/cv_bridge.hpp>

#include <opencv2/opencv.hpp>

#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/videodev2.h>

#include <atomic>
#include <thread>

static int xioctl(int fd, unsigned long req, void* arg)
{
    int r;
    do { r = ioctl(fd, req, arg); } while (r == -1 && errno == EINTR);
    return r;
}

class StereoCameraNode : public rclcpp::Node
{
public:
    StereoCameraNode() : Node("stereo_camera")
    {
        declare_parameter("device",  "/dev/video4");
        declare_parameter("width",   2560);
        declare_parameter("height",  800);
        declare_parameter("fps",     30);
        declare_parameter("n_bufs",  4);

        device_ = get_parameter("device").as_string();
        W_      = get_parameter("width").as_int();
        H_      = get_parameter("height").as_int();
        fps_    = get_parameter("fps").as_int();
        nbufs_  = get_parameter("n_bufs").as_int();

        pub_left_  = create_publisher<sensor_msgs::msg::Image>("camera/left/image_raw",  10);
        pub_right_ = create_publisher<sensor_msgs::msg::Image>("camera/right/image_raw", 10);

        if (!init_v4l2()) {
            RCLCPP_FATAL(get_logger(), "V4L2 初始化失败，退出");
            throw std::runtime_error("V4L2 init failed");
        }

        capture_thread_ = std::thread(&StereoCameraNode::capture_loop, this);
        RCLCPP_INFO(get_logger(), "节点启动: %s  %dx%d @ %d fps", device_.c_str(), W_, H_, fps_);
    }

    ~StereoCameraNode()
    {
        running_ = false;
        if (capture_thread_.joinable()) capture_thread_.join();

        v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        xioctl(fd_, VIDIOC_STREAMOFF, &type);
        for (int i = 0; i < nbufs_; i++) munmap(bufs_[i].ptr, bufs_[i].len);
        close(fd_);
        RCLCPP_INFO(get_logger(), "节点已关闭");
    }

private:
    // ── 参数 ────────────────────────────────────────────────────────────────
    std::string device_;
    int W_, H_, fps_, nbufs_;

    // ── ROS2 发布者 ────────────────────────────────────────────────────────
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr pub_left_, pub_right_;

    // ── V4L2 状态 ──────────────────────────────────────────────────────────
    int fd_{-1};
    struct BufEntry { void* ptr; size_t len; };
    std::vector<BufEntry> bufs_;

    // ── 采集线程 ───────────────────────────────────────────────────────────
    std::thread    capture_thread_;
    std::atomic<bool> running_{true};

    // ── V4L2 初始化 ────────────────────────────────────────────────────────
    bool init_v4l2()
    {
        fd_ = open(device_.c_str(), O_RDWR | O_NONBLOCK);
        if (fd_ < 0) {
            RCLCPP_ERROR(get_logger(), "open %s 失败: %s", device_.c_str(), strerror(errno));
            return false;
        }

        // 格式: MJPEG
        v4l2_format fmt{};
        fmt.type                = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        fmt.fmt.pix.width       = W_;
        fmt.fmt.pix.height      = H_;
        fmt.fmt.pix.pixelformat = V4L2_PIX_FMT_MJPEG;
        fmt.fmt.pix.field       = V4L2_FIELD_NONE;
        if (xioctl(fd_, VIDIOC_S_FMT, &fmt) < 0) {
            RCLCPP_ERROR(get_logger(), "VIDIOC_S_FMT 失败");
            return false;
        }

        // 帧率
        v4l2_streamparm parm{};
        parm.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        parm.parm.capture.timeperframe = { 1, (unsigned)fps_ };
        xioctl(fd_, VIDIOC_S_PARM, &parm);

        // 申请 mmap 缓冲
        v4l2_requestbuffers req{};
        req.count  = nbufs_;
        req.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        req.memory = V4L2_MEMORY_MMAP;
        if (xioctl(fd_, VIDIOC_REQBUFS, &req) < 0) {
            RCLCPP_ERROR(get_logger(), "VIDIOC_REQBUFS 失败");
            return false;
        }

        bufs_.resize(nbufs_);
        for (int i = 0; i < nbufs_; i++) {
            v4l2_buffer buf{};
            buf.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            buf.memory = V4L2_MEMORY_MMAP;
            buf.index  = i;
            xioctl(fd_, VIDIOC_QUERYBUF, &buf);
            bufs_[i].len = buf.length;
            bufs_[i].ptr = mmap(nullptr, buf.length,
                                PROT_READ | PROT_WRITE, MAP_SHARED, fd_, buf.m.offset);
            xioctl(fd_, VIDIOC_QBUF, &buf);
        }

        v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        if (xioctl(fd_, VIDIOC_STREAMON, &type) < 0) {
            RCLCPP_ERROR(get_logger(), "VIDIOC_STREAMON 失败");
            return false;
        }
        return true;
    }

    // ── 采集主循环（独立线程）──────────────────────────────────────────────
    void capture_loop()
    {
        int frame_count = 0;
        int64_t t0_us   = 0;

        while (running_ && rclcpp::ok()) {
            fd_set fds;
            FD_ZERO(&fds);
            FD_SET(fd_, &fds);
            timeval tv{2, 0};
            if (select(fd_ + 1, &fds, nullptr, nullptr, &tv) <= 0) continue;

            v4l2_buffer buf{};
            buf.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            buf.memory = V4L2_MEMORY_MMAP;
            if (xioctl(fd_, VIDIOC_DQBUF, &buf) < 0) continue;

            // ── 硬件时间戳 (CLOCK_MONOTONIC, 1μs 精度) 直接写入 header.stamp ──
            // 与 IMU / LiDAR 驱动的 CLOCK_MONOTONIC 时间域一致，可直接做时间差，
            // 无需额外 timestamp topic。
            // message_filters::ApproximateTimeSynchronizer 读取此字段来对齐传感器。
            builtin_interfaces::msg::Time stamp;
            stamp.sec    = static_cast<int32_t>(buf.timestamp.tv_sec);
            stamp.nanosec = static_cast<uint32_t>(buf.timestamp.tv_usec * 1000u);

            // 解码 MJPEG
            std::vector<uint8_t> raw(
                static_cast<uint8_t*>(bufs_[buf.index].ptr),
                static_cast<uint8_t*>(bufs_[buf.index].ptr) + buf.bytesused);
            cv::Mat combined = cv::imdecode(raw, cv::IMREAD_COLOR);

            xioctl(fd_, VIDIOC_QBUF, &buf);  // 立即归还缓冲区

            if (combined.empty()) continue;

            // 裁切左右图像（左右共享同一时间戳 → 硬件同步）
            int w = combined.cols;
            cv::Mat left  = combined(cv::Rect(0,     0, w / 2, H_));
            cv::Mat right = combined(cv::Rect(w / 2, 0, w / 2, H_));

            publish(pub_left_,  left,  stamp, "camera_left");
            publish(pub_right_, right, stamp, "camera_right");

            // 每 30 帧打印一次实际帧率
            int64_t ts_us = (int64_t)stamp.sec * 1'000'000 + stamp.nanosec / 1000;
            if (frame_count++ == 0) t0_us = ts_us;
            if (frame_count % 30 == 0) {
                double elapsed_s = (ts_us - t0_us) / 1e6;
                RCLCPP_INFO(get_logger(), "frame %4d  actual_fps=%.1f",
                            frame_count, (frame_count - 1) / elapsed_s);
            }
        }
    }

    // ── 发布一帧 ───────────────────────────────────────────────────────────
    void publish(
        rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr& pub,
        const cv::Mat& img,
        const builtin_interfaces::msg::Time& stamp,
        const std::string& frame_id)
    {
        std_msgs::msg::Header hdr;
        hdr.stamp    = stamp;
        hdr.frame_id = frame_id;

        auto msg = cv_bridge::CvImage(hdr, sensor_msgs::image_encodings::BGR8, img)
                       .toImageMsg();
        pub->publish(*msg);
    }
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<StereoCameraNode>());
    rclcpp::shutdown();
    return 0;
}
