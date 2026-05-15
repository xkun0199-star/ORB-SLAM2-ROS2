#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image
from builtin_interfaces.msg import Time


def stamp_to_sec(stamp: Time) -> float:
    return stamp.sec + stamp.nanosec * 1e-9


class ImageSubscriber(Node):
    def __init__(self):
        super().__init__("image_subscriber")
        topics = ["/camera/left/image_raw", "/camera/right/image_raw"]
        for topic in topics:
            self.create_subscription(Image, topic, self._make_cb(topic), 10)
        self.get_logger().info("Subscribing to: " + ", ".join(topics))

    def _make_cb(self, topic: str):
        def cb(msg: Image):
            stamp = stamp_to_sec(msg.header.stamp)
            now = self.get_clock().now().nanoseconds * 1e-9
            latency = now - stamp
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
