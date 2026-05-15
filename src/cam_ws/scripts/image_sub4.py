#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image
from builtin_interfaces.msg import Time
from rclpy.qos import QoSProfile, ReliabilityPolicy, HistoryPolicy

def stamp_to_sec(stamp: Time) -> float:
    return stamp.sec + stamp.nanosec * 1e-9

class ImageSubscriber(Node):
    def __init__(self):
        super().__init__("image_subscriber")
        
        qos_profile = QoSProfile(
            reliability=ReliabilityPolicy.BEST_EFFORT, 
            history=HistoryPolicy.KEEP_LAST,
            depth=1  
        )

        # 初始化统计字典
        self.stats = {
            "/camera/left/image_raw":  {"count": 0, "fps": 0.0},
            "/camera/right/image_raw": {"count": 0, "fps": 0.0}
        }
        
        # 记录上一次统计的时间点
        self.last_time = self.get_clock().now()

        topics = list(self.stats.keys())
        for topic in topics:
            self.create_subscription(Image, topic, self._make_cb(topic), qos_profile)
            
        # 创建定时器，每 1.0 秒计算并重置一次计数
        self.timer = self.create_timer(1.0, self._stats_timer_cb)
            
        self.get_logger().info("Subscribing to: " + ", ".join(topics) + " with Windowed FPS Stats")

    def _stats_timer_cb(self):
        # 计算距离上次统计经过的时间
        current_time = self.get_clock().now()
        duration = (current_time - self.last_time).nanoseconds / 1e9
        
        if duration > 0:
            for topic in self.stats:
                # 计算过去 1 秒内的平均 FPS
                self.stats[topic]["fps"] = self.stats[topic]["count"] / duration
                # 重置计数器
                self.stats[topic]["count"] = 0
        
        self.last_time = current_time

    def _make_cb(self, topic: str):
        def cb(msg: Image):
            # 累加接收到的帧数
            self.stats[topic]["count"] += 1
            
            # 计算当前帧的延迟[cite: 7]
            stamp = stamp_to_sec(msg.header.stamp)
            now = self.get_clock().now().nanoseconds * 1e-9
            latency = now - stamp
            
            # 获取定时器计算出的 FPS
            actual_fps = self.stats[topic]["fps"]

            # 打印信息
            self.get_logger().info(
                f"[{topic}] 1s-FPS={actual_fps:>4.1f} | "
                f"latency={latency*1000:>5.1f}ms | "
                f"{msg.width}x{msg.height}"
            )
        return cb

def main():
    rclpy.init()
    node = ImageSubscriber()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == "__main__":
    main()