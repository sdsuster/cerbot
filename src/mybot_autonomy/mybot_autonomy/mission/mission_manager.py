
import rclpy
from rclpy.node import Node
from std_msgs.msg import String

from enum import Enum


class MissionState(Enum):
    IDLE = 'IDLE'
    SEARCHING = 'SEARCHING'
    TRACKING = 'TRACKING'
    RECOVERING = 'RECOVERING'
    STOPPED = 'STOPPED'


class MissionManager(Node):

    def __init__(self):
        super().__init__('mission_manager')

        # Current mission state
        self.current_state = MissionState.IDLE

        # Publisher
        self.state_pub = self.create_publisher(
            String,
            '/mission/state',
            10
        )
        self.declare_parameter('loop_rate', 10.0)

        loop_rate = self.get_parameter('loop_rate').value
        timer_period = 1.0 / loop_rate

        self.timer = self.create_timer(
            timer_period,
            self.timer_callback
        )

        # Publish initial state
        self.publish_state()

        self.get_logger().info('Mission Manager started')

    def publish_state(self):
        msg = String()
        msg.data = self.current_state.value

        self.state_pub.publish(msg)

        self.get_logger().info(
            f'Mission state: {self.current_state.value}'
        )

    def transition_to(self, new_state: MissionState):
        if self.current_state == new_state:
            return

        self.current_state = new_state
        self.publish_state()


def main(args=None):
    rclpy.init(args=args)

    node = MissionManager()

    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
