import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import ComposableNodeContainer, Node
from launch_ros.descriptions import ComposableNode


def generate_launch_description():
    bringup_dir = get_package_share_directory("robot_bringup")
    perc_dir = get_package_share_directory("rag_perception")
    map_dir = get_package_share_directory("target_mapper")

    d435_yaml = os.path.join(bringup_dir, "config", "d435_params.yaml")
    perc_yaml = os.path.join(perc_dir, "config", "perception.yaml")
    map_yaml = os.path.join(map_dir, "config", "mapper.yaml")

    static_odom = LaunchConfiguration("static_odom")
    cam_x = LaunchConfiguration("cam_x")
    cam_y = LaunchConfiguration("cam_y")
    cam_z = LaunchConfiguration("cam_z")
    cam_roll = LaunchConfiguration("cam_roll")
    cam_pitch = LaunchConfiguration("cam_pitch")
    cam_yaw = LaunchConfiguration("cam_yaw")

    container = ComposableNodeContainer(
        name="vision_container",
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
            ComposableNode(
                package="rag_perception",
                plugin="rag_perception::YoloComponent",
                name="yolo_perception",
                parameters=[perc_yaml],
                extra_arguments=[{"use_intra_process_comms": True}],
            ),
            ComposableNode(
                package="target_mapper",
                plugin="target_mapper::MapperComponent",
                name="target_mapper",
                parameters=[map_yaml],
                extra_arguments=[{"use_intra_process_comms": True}],
            ),
        ],
    )

    tf_base_to_cam = Node(
        package="tf2_ros",
        executable="static_transform_publisher",
        name="tf_base_to_cam",
        arguments=[
            "--x", cam_x, "--y", cam_y, "--z", cam_z,
            "--roll", cam_roll, "--pitch", cam_pitch, "--yaw", cam_yaw,
            "--frame-id", "base_link", "--child-frame-id", "camera_link",
        ],
    )

    tf_odom_to_base = Node(
        package="tf2_ros",
        executable="static_transform_publisher",
        name="tf_odom_to_base_dummy",
        condition=IfCondition(static_odom),
        arguments=[
            "--x", "0", "--y", "0", "--z", "0",
            "--roll", "0", "--pitch", "0", "--yaw", "0",
            "--frame-id", "odom", "--child-frame-id", "base_link",
        ],
    )

    return LaunchDescription([
        DeclareLaunchArgument("static_odom", default_value="true"),
        DeclareLaunchArgument("cam_x", default_value="0.0"),
        DeclareLaunchArgument("cam_y", default_value="-0.15"),
        DeclareLaunchArgument("cam_z", default_value="0.45"),
        DeclareLaunchArgument("cam_roll", default_value="0.0"),
        DeclareLaunchArgument("cam_pitch", default_value="0.5236"),
        DeclareLaunchArgument("cam_yaw", default_value="-1.5708"),
        container,
        tf_base_to_cam,
        tf_odom_to_base,
    ])
