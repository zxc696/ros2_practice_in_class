from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    test_pkg_share = get_package_share_directory('test_pkg')

    return LaunchDescription([
    # Step1. Gazebo
    IncludeLaunchDescription(PythonLaunchDescriptionSource(
        os.path.join(get_package_share_directory('turtlebot3_gazebo'),
            'launch', 'turtlebot3_world.launch.py'))),
    
    # Step2. Map Server
    Node(
        package='nav2_map_server',
        executable='map_server',
        name='map_server',
        parameters=[{'yaml_filename': os.path.join(test_pkg_share, 'map', 'my_map.yaml')}]),

    # Step3. Lifecycle Manager
    Node(
        package='nav2_lifecycle_manager',
        executable='lifecycle_manager',
        name='lifecycle_manager_map',
        parameters=[{'autostart': True, 'node_names': ['map_server']}]),
    
    # Step4. Wall Follower
    Node(package='test_pkg', executable='wall_follower', output='screen'),

    # Step5. TF map->odom
    Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        arguments=['0','0','0','0','0','0', '1', 'map','odom']),

    # Step6. RViz2
    Node(
        package='rviz2', executable='rviz2', output='screen',
        arguments=['-d', '/home/es912/ros2_ws/src/test_pkg/rviz/map.rviz']),
    ])
