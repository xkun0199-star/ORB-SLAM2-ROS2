#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image
from builtin_interfaces.msg import Time
from rclpy.qos import QoSProfile, ReliabilityPolicy, HistoryPolicy # 导入 QoS 库

def stamp_to_sec(stamp: Time) -> float:
    return stamp.sec + stamp.nanosec * 1e-9

class ImageSubscriber(Node):
    def __init__(self):
        super().__init__("image_subscriber")
        
        # 1. 定义与发送端匹配的 QoS 配置
        qos_profile = QoSProfile(
            reliability=ReliabilityPolicy.BEST_EFFORT, # 必须改为 Best Effort
            history=HistoryPolicy.KEEP_LAST,
            depth=1  # 图像传输，深度设为 1 即可，只读最新帧
        )

        topics = ["/camera/left/image_raw", "/camera/right/image_raw"]
        for topic in topics:
            # 2. 在创建订阅时应用这个 qos_profile
            self.create_subscription(Image, topic, self._make_cb(topic), qos_profile)
            
        self.get_logger().info("Subscribing to: " + ", ".join(topics) + " with Best Effort QoS")

    def _make_cb(self, topic: str):
        def cb(msg: Image):
            stamp = stamp_to_sec(msg.header.stamp)
            now = self.get_clock().now().nanoseconds * 1e-9
            latency = now - stamp
            # 注意：如果 latency 依然很大，可能是因为硬件时间戳和系统时间基准不同
            self.get_logger().info(
                f"[{topic}] stamp={stamp:.6f}s  latency={latency*1000:.1f}ms"
                f"  {msg.width}x{msg.height}  enc={msg.encoding}"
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
