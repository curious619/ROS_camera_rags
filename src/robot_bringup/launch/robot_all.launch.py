import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource


def generate_launch_description():
    bringup_dir = get_package_share_directory("robot_bringup")
    vision = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(bringup_dir, "launch", "vision_only.launch.py")
        ),
        launch_arguments={"static_odom": "false"}.items(),
    )
    # 後で arm_planner / mcu_bridge (SocketCAN) をここに追加
    return LaunchDescription([vision])
