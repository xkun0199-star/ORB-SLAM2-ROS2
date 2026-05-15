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
        
        # 1. 定义与发送端匹配的 QoS 配置
        qos_profile = QoSProfile(
            reliability=ReliabilityPolicy.BEST_EFFORT, 
            history=HistoryPolicy.KEEP_LAST,
            depth=1  
        )

        # 用于存储每个 topic 上一帧的时间戳，实现独立计数
        self.last_stamps = {} 

        topics = ["/camera/left/image_raw", "/camera/right/image_raw"]
        for topic in topics:
            self.create_subscription(Image, topic, self._make_cb(topic), qos_profile)
            
        self.get_logger().info("Subscribing to: " + ", ".join(topics) + " with Best Effort QoS")

    def _make_cb(self, topic: str):
        def cb(msg: Image):
            # 获取当前帧的硬件/发送端时间戳
            stamp = stamp_to_sec(msg.header.stamp)
            
            # 计算接收延迟
            now = self.get_clock().now().nanoseconds * 1e-9
            latency = now - stamp
            
            # --- 新增：计算实际 FPS ---
            actual_fps = 0.0
            if topic in self.last_stamps:
                actual_interval = stamp - self.last_stamps[topic]
                if actual_interval > 0:
                    actual_fps = 1.0 / actual_interval
            
            # 更新上一帧时间戳记录
            self.last_stamps[topic] = stamp
            # -----------------------

            # 打印包含 FPS 和 Latency 的信息
            self.get_logger().info(
                f"[{topic}] FPS={actual_fps:>4.1f} | "
                f"stamp={stamp:.6f}s | latency={latency*1000:>5.1f}ms | "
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