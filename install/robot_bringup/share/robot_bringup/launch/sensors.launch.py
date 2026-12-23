import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import ComposableNodeContainer, Node
from launch_ros.descriptions import ComposableNode


def generate_launch_description():
    d435_yaml = os.path.join(
        get_package_share_directory("robot_bringup"), "config", "d435_params.yaml"
    )
    container = ComposableNodeContainer(
        name="sensor_container",
        namespace="",
        package="rclcpp_components",
        executable="component_container_mt",
        output="screen",
        composable_node_descriptions=[
            ComposableNode(
                package="realsense2_camera",
                plugin="realsense2_camera::RealSenseNodeFactory",
                name="camera",
                namespace="camera",
                parameters=[d435_yaml],
                extra_arguments=[{"use_intra_process_comms": True}],
            ),
        ],
    )
    tf_base_to_cam = Node(
        package="tf2_ros",
        executable="static_transform_publisher",
        name="tf_base_to_cam",
        arguments=[
            "--x", LaunchConfiguration("cam_x"),
            "--y", LaunchConfiguration("cam_y"),
            "--z", LaunchConfiguration("cam_z"),
            "--roll", LaunchConfiguration("cam_roll"),
            "--pitch", LaunchConfiguration("cam_pitch"),
            "--yaw", LaunchConfiguration("cam_yaw"),
            "--frame-id", "base_link", "--child-frame-id", "camera_link",
        ],
    )
    return LaunchDescription([
        DeclareLaunchArgument("cam_x", default_value="0.0"),
        DeclareLaunchArgument("cam_y", default_value="-0.15"),
        DeclareLaunchArgument("cam_z", default_value="0.45"),
        DeclareLaunchArgument("cam_roll", default_value="0.0"),
        DeclareLaunchArgument("cam_pitch", default_value="0.5236"),
        DeclareLaunchArgument("cam_yaw", default_value="-1.5708"),
        container,
        tf_base_to_cam,
    ])
