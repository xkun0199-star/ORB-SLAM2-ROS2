
# 编译使用
cd /home/user/usb_ws
colcon build --packages-select stereo_camera --symlink-install
source install/setup.bash
ros2 launch stereo_camera stereo_cam.launch
ros2 launch stereo_camera stereo_cam.launch show_image:=true use_rviz:=true width:=1280 height:=480

---------------------------------------------------------------------------------
--------------------------------------------------------------------------------
# 相机参数配置
fps支持 5 ，10, 15 ，25 ，60，120
帧率支持
	Type: Video Capture

	[0]: 'MJPG' (Motion-JPEG, compressed)
		Size: Discrete 2560x800
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 1280x800
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 1280x792
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 2560x720
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 1280x720
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 1280x712
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 1600x600
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 800x600
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 800x592
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 1280x480
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 640x480
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 640x472
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 1280x400
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 640x400
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 640x392
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 640x240
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 320x240
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 320x232
			Interval: Discrete 0.008s (120.000 fps)
			Interval: Discrete 0.017s (60.000 fps)
			Interval: Discrete 0.040s (25.000 fps)
			Interval: Discrete 0.067s (15.000 fps)
			Interval: Discrete 0.100s (10.000 fps)
			Interval: Discrete 0.200s (5.000 fps)
	[1]: 'YUYV' (YUYV 4:2:2)
		Size: Discrete 2560x800
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 1280x800
			Interval: Discrete 0.100s (10.000 fps)
		Size: Discrete 1280x792
			Interval: Discrete 0.100s (10.000 fps)
		Size: Discrete 2560x720
			Interval: Discrete 0.200s (5.000 fps)
		Size: Discrete 1280x720
			Interval: Discrete 0.100s (10.000 fps)
		Size: Discrete 1280x712
			Interval: Discrete 0.100s (10.000 fps)
		Size: Discrete 1600x600
			Interval: Discrete 0.100s (10.000 fps)
		Size: Discrete 800x600
			Interval: Discrete 0.067s (15.000 fps)
		Size: Discrete 800x592
			Interval: Discrete 0.067s (15.000 fps)
		Size: Discrete 1280x480
			Interval: Discrete 0.067s (15.000 fps)
		Size: Discrete 640x480
			Interval: Discrete 0.040s (25.000 fps)
		Size: Discrete 640x472
			Interval: Discrete 0.040s (25.000 fps)
		Size: Discrete 1280x400
			Interval: Discrete 0.067s (15.000 fps)
		Size: Discrete 640x400
			Interval: Discrete 0.040s (25.000 fps)
		Size: Discrete 640x392
			Interval: Discrete 0.040s (25.000 fps)
		Size: Discrete 640x240
			Interval: Discrete 0.040s (25.000 fps)
		Size: Discrete 320x240
			Interval: Discrete 0.008s (120.000 fps)
		Size: Discrete 320x232
			Interval: Discrete 0.008s (120.000 fps)

v4l2-ctl -d /dev/video4 -l   查看相机参数
v4l2-ctl -d /dev/video4 --list-formats-ext  列出相机分辨率和格式
v4l2-ctl -d /dev/video4 -c power_line_frequency=1
power_line_frequency 0 关闭反闪烁补偿  
                     1  50Hz 电网环境，为了避开灯光频闪，驱动会倾向于将曝光时间设定为 1/50s (20ms) 的整数倍  
                     2   60Hz 电网环境 允许曝光时间以 1/60s 为基准。在 60Hz 模式下，驱动通常允许跑 30fps 或 60fps，因为这些数值与 60Hz 是倍数关系

v4l2-ctl -d /dev/video4 -c auto_exposure=   1 手动曝光  
                                            3 自动曝光

v4l2-ctl -d /dev/video4 -c exposure_time_absolute=  156 单位（100us）手动曝光参数设置


v4l2-ctl -d /dev/video4 -c gain=      200       将增益设置为 200（根据实际画面亮度微调）

# linux 指令

uname -m  架构
top
free -h
#查看设备节点
ls /dev/video*
#配置启动文件
修改/cam_ws/launch路径下 stereo_cam.launch文件的参数，将default修改为自己的设备节点
 <arg name="device"     default="/dev/video4" description="V4L2 设备路径"/>
--------------------------------------------------------------------------------------------------------------------------------------------
时间戳问题的完整回答：

不需要额外发布时间戳 topic。sensor_msgs/Image 的 header.stamp 就是 ROS2 传感器同步的标准接口，代码里已将 buf.timestamp（内核 CLOCK_MONOTONIC，精度 1μs）直接写入这个字段。

后续与 IMU 同步的写法：


// 在订阅端用 message_filters
#include <message_filters/subscriber.h>
#include <message_filters/sync_policies/approximate_time.h>

// ApproximateTimeSynchronizer 直接读 header.stamp，
// 与 IMU sensor_msgs/Imu 的 header.stamp 做时间对齐
左右图像共享同一个 stamp（来自同一个 buf），天然硬件同步，做双目匹配不需要时间补偿

