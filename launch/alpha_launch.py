# Developer: Mike Degany, mike.degany@gmail.com

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, ExecuteProcess, RegisterEventHandler, LogInfo
from launch.substitutions import LaunchConfiguration, PythonExpression
from launch_ros.actions import Node
from launch.conditions import IfCondition
from launch.event_handlers import OnProcessExit

def generate_launch_description():
    # Arguments
    bag_arg = DeclareLaunchArgument(
        'bag',
        default_value='/media/thisparticle/Data3/GEODE/sensor_data/Offroad/Offroad7_alpha.bag',
        description='Path to the bag file'
    )
    
    folder_arg = DeclareLaunchArgument(
        'folder',
        default_value=PythonExpression(["'", LaunchConfiguration('bag'), "'.replace('.bag', '/')"]),
        description='Output folder'
    )

    # Topics
    rgb_left_compressed_topic = DeclareLaunchArgument('rgb_left_compressed_topic', default_value='/left_camera/compressed')
    rgb_right_compressed_topic = DeclareLaunchArgument('rgb_right_compressed_topic', default_value='/right_camera/compressed')
    velodyne_topic = DeclareLaunchArgument('velodyne_topic', default_value='/velodyne_points')
    imu_topic = DeclareLaunchArgument('imu_topic', default_value='/imu/data')
    lidar_type = DeclareLaunchArgument('lidar_type', default_value='Velodyne')

    # Folders
    rgb_left_folder = DeclareLaunchArgument('rgb_left_folder', default_value='Camera/image_left/')
    rgb_right_folder = DeclareLaunchArgument('rgb_right_folder', default_value='Camera/image_right/')
    velodyne_folder = DeclareLaunchArgument('velodyne_folder', default_value='LiDAR/bin/')
    imu_folder = DeclareLaunchArgument('imu_folder', default_value='IMU/')

    # Time
    start_time = DeclareLaunchArgument('start_time', default_value='-1.0')
    end_time = DeclareLaunchArgument('end_time', default_value='-1.0')

    # Create Directories
    create_dirs = ExecuteProcess(
        cmd=[
            'ros2', 'run', 'ros2bag_extractor', 'createDirectories.sh',
            '-f', LaunchConfiguration('folder'),
            LaunchConfiguration('rgb_left_folder'),
            LaunchConfiguration('rgb_right_folder'),
            LaunchConfiguration('velodyne_folder'),
            LaunchConfiguration('imu_folder')
        ],
        output='screen'
    )
    # Note: 'ros2 run' might not work if script is not installed as executable in lib. 
    # Usually we install it to share/ros2bag_extractor/scripts or lib/ros2bag_extractor.
    # In CMakeLists I installed Utils lib and nodes. I need to install script.

    # Nodes
    rgb_left_extractor = Node(
        package='ros2bag_extractor',
        executable='Comimg2jpg',
        name='rgb_left_extractor',
        output='screen',
        parameters=[{
            'folder': PythonExpression(["'", LaunchConfiguration('folder'), LaunchConfiguration('rgb_left_folder'), "'"]),
            'topic': LaunchConfiguration('rgb_left_compressed_topic'),
            'bag': LaunchConfiguration('bag'),
            'start_time': LaunchConfiguration('start_time'),
            'end_time': LaunchConfiguration('end_time')
        }]
    )

    rgb_right_extractor = Node(
        package='ros2bag_extractor',
        executable='Comimg2jpg',
        name='rgb_right_extractor',
        output='screen',
        parameters=[{
            'folder': PythonExpression(["'", LaunchConfiguration('folder'), LaunchConfiguration('rgb_right_folder'), "'"]),
            'topic': LaunchConfiguration('rgb_right_compressed_topic'),
            'bag': LaunchConfiguration('bag'),
            'start_time': LaunchConfiguration('start_time'),
            'end_time': LaunchConfiguration('end_time')
        }]
    )

    velodyne_extractor = Node(
        package='ros2bag_extractor',
        executable='pc2bin',
        name='velodyne_extractor',
        output='screen',
        parameters=[{
            'folder': PythonExpression(["'", LaunchConfiguration('folder'), LaunchConfiguration('velodyne_folder'), "'"]),
            'topic': LaunchConfiguration('velodyne_topic'),
            'bag': LaunchConfiguration('bag'),
            'lidar_type': LaunchConfiguration('lidar_type'),
            'start_time': LaunchConfiguration('start_time'),
            'end_time': LaunchConfiguration('end_time')
        }]
    )

    imu_extractor = Node(
        package='ros2bag_extractor',
        executable='imu2txt',
        name='imu_extractor',
        output='screen',
        parameters=[{
            'folder': PythonExpression(["'", LaunchConfiguration('folder'), LaunchConfiguration('imu_folder'), "'"]),
            'topic': LaunchConfiguration('imu_topic'),
            'bag': LaunchConfiguration('bag'),
            'start_time': LaunchConfiguration('start_time'),
            'end_time': LaunchConfiguration('end_time')
        }]
    )

    return LaunchDescription([
        bag_arg, folder_arg,
        rgb_left_compressed_topic, rgb_right_compressed_topic,
        velodyne_topic, imu_topic, lidar_type,
        rgb_left_folder, rgb_right_folder, velodyne_folder, imu_folder,
        start_time, end_time,
        create_dirs,
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=create_dirs,
                on_exit=[
                    LogInfo(msg='Directories created, starting extractors...'),
                    rgb_left_extractor,
                    rgb_right_extractor,
                    velodyne_extractor,
                    imu_extractor
                ]
            )
        )
    ])

