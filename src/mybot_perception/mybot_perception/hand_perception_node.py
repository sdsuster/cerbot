
import os

import cv2
import mediapipe as mp
import rclpy

from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data

from sensor_msgs.msg import Image
from shared_interfaces.msg import DetectedArm, Obj
from cv_bridge import CvBridge

from mediapipe.tasks import python
from mediapipe.tasks.python import vision


class HandPerceptionNode(Node):

    def __init__(self):
        super().__init__('hand_perception')

        self.bridge = CvBridge()

        # Load MediaPipe model
        model_path = os.environ.get(
            'HAND_LANDMARKER_MODEL',
            '/opt/models/hand_landmarker.task'
        )

        if not os.path.exists(model_path):
            raise FileNotFoundError(f'Model not found: {model_path}')
        base_options = python.BaseOptions(
            model_asset_path=model_path,
            delegate=python.BaseOptions.Delegate.GPU
        )

        options = vision.HandLandmarkerOptions(
            base_options=base_options,
            running_mode=vision.RunningMode.IMAGE,
            num_hands=2,
            min_hand_detection_confidence=0.5,
            min_hand_presence_confidence=0.5,
            min_tracking_confidence=0.5
        )

        self.landmarker = vision.HandLandmarker.create_from_options(
            options
        )

        # Image subscriber
        self.image_sub = self.create_subscription(
            Image,
            '/camera/image_raw',
            self.image_callback,
            qos_profile_sensor_data
        )

        # Annotated image publisher
        self.image_pub = self.create_publisher(
            Image,
            '/perception/hand_landmarks/image',
            qos_profile_sensor_data
        )
        self.detected_arm_pub = self.create_publisher(
            DetectedArm,
            '/detected_arm',
            qos_profile_sensor_data
        )

        self.detected_arms = []

        self.get_logger().info('Hand Perception Node started')
        self.get_logger().info(f'Model: {model_path}')
        self.get_logger().info('Waiting for camera images...')

    def draw_bounding_box(self, frame, landmarks, hand_index):

        height, width, _ = frame.shape

        # Get minimum and maximum landmark coordinates
        x_min = min(point.x for point in landmarks)
        x_max = max(point.x for point in landmarks)
        y_min = min(point.y for point in landmarks)
        y_max = max(point.y for point in landmarks)

        # Convert normalized coordinates to pixels
        x_min = int(x_min * width)
        x_max = int(x_max * width)
        y_min = int(y_min * height)
        y_max = int(y_max * height)

        # Draw bounding box
        cv2.rectangle(
            frame,
            (x_min, y_min),
            (x_max, y_max),
            (0, 255, 0),
            2
        )

        # Draw label
        cv2.putText(
            frame,
            f'Hand {hand_index + 1}',
            (x_min, max(y_min - 10, 20)),
            cv2.FONT_HERSHEY_SIMPLEX,
            0.6,
            (0, 255, 0),
            2
        )

        return ((x_min+x_max)/2 , (y_min+y_max)/2)

    def image_callback(self, msg):

        try:
            # Convert ROS image to OpenCV BGR
            frame = self.bridge.imgmsg_to_cv2(
                msg,
                desired_encoding='bgr8'
            )

            # Convert BGR to RGB for MediaPipe
            rgb_frame = cv2.cvtColor(
                frame,
                cv2.COLOR_BGR2RGB
            )

            mp_image = mp.Image(
                image_format=mp.ImageFormat.SRGB,
                data=rgb_frame
            )

            # Run MediaPipe inference
            result = self.landmarker.detect(mp_image)

            hand_count = len(result.hand_landmarks)

            arms = []

            # Draw bounding boxes
            for index, landmarks in enumerate(result.hand_landmarks):
                x, y = self.draw_bounding_box(frame, landmarks, index)
                arms.append(Obj(x=x, y=y))

            # Draw detection count
            cv2.putText(
                frame,
                f'Hands detected: {hand_count}',
                (10, 30),
                cv2.FONT_HERSHEY_SIMPLEX,
                0.8,
                (255, 0, 0),
                2
            )

            # Convert annotated image to ROS Image
            output_msg = self.bridge.cv2_to_imgmsg(
                frame,
                encoding='bgr8'
            )

            output_msg.header = msg.header

            self.image_pub.publish(output_msg)

            if(arms.__len__() == 0):
                if(self.detected_arms.__len__() != 0):
                    self.detected_arm_pub.publish(DetectedArm())
                
            else:
        
                msg = DetectedArm()
                msg.detected_arms = arms
                
                self.detected_arm_pub.publish(msg)

            
            self.detected_arms = arms

        except Exception as e:
            self.get_logger().error(
                f'Image processing failed: {e}'
            )

    def destroy_node(self):
        self.landmarker.close()
        super().destroy_node()


def main(args=None):

    rclpy.init(args=args)

    node = HandPerceptionNode()

    try:
        rclpy.spin(node)

    except KeyboardInterrupt:
        pass

    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
