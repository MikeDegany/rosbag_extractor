# Developer: Mike Degany, mike.degany@gmail.com

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, ExecuteProcess
from launch.substitutions import LaunchConfiguration, PythonExpression
from launch_ros.actions import Node

def generate_launch_description():
    # Arguments
    bag_arg = DeclareLaunchArgument(
        'bag',
        default_value='/media/thisparticle/Data3/GEODE/sensor_data/Offroad/Offroad7_beta.bag'
    )
    folder_arg = DeclareLaunchArgument(
        'folder',
        default_value=PythonExpression(["'", LaunchConfiguration('bag'), "'.replace('.bag', '/')"])
    )

    # Topics
    rgb_left_compressed_topic = DeclareLaunchArgument('rgb_left_compressed_topic', default_value='/left_camera/image/compressed')
    rgb_right_compressed_topic = DeclareLaunchArgument('rgb_right_compressed_topic', default_value='/right_camera/image/compressed')
    range_image_topic = DeclareLaunchArgument('range_image_topic', default_value='/ouster/range_image')
    reflec_image_topic = DeclareLaunchArgument('reflec_image_topic', default_value='/ouster/reflec_image')
    pointcloud_topic = DeclareLaunchArgument('pointcloud_topic', default_value='/ouster/points')
    imu_topic = DeclareLaunchArgument('imu_topic', default_value='/imu/data')
    imu_topic_ouster = DeclareLaunchArgument('imu_topic_ouster', default_value='/ouster/imu')
    lidar_type = DeclareLaunchArgument('lidar_type', default_value='Ouster')

    # Folders
    rgb_left_folder = DeclareLaunchArgument('rgb_left_folder', default_value='Camera/image_left/')
    rgb_right_folder = DeclareLaunchArgument('rgb_right_folder', default_value='Camera/image_right/')
    range_image_folder = DeclareLaunchArgument('range_image_folder', default_value='LiDAR/range_image/')
    reflec_image_folder = DeclareLaunchArgument('reflec_image_folder', default_value='LiDAR/reflec_image/')
    pointcloud_folder = DeclareLaunchArgument('pointcloud_folder', default_value='LiDAR/bin/')
    imu_folder = DeclareLaunchArgument('imu_folder', default_value='imu/')
    imu_folder_ouster = DeclareLaunchArgument('imu_folder_ouster', default_value='LiDAR/imu/')

    start_time = DeclareLaunchArgument('start_time', default_value='-1.0')
    end_time = DeclareLaunchArgument('end_time', default_value='-1.0')

    create_dirs = ExecuteProcess(
        cmd=[
            'ros2', 'run', 'ros2bag_extractor', 'createDirectories.sh',
            '-f', LaunchConfiguration('folder'),
            LaunchConfiguration('rgb_left_folder'),
            LaunchConfiguration('rgb_right_folder'),
            LaunchConfiguration('pointcloud_folder'),
            LaunchConfiguration('imu_folder_ouster'),
            LaunchConfiguration('range_image_folder'),
            LaunchConfiguration('reflec_image_folder'),
            LaunchConfiguration('imu_folder')
        ],
        output='screen'
    )

    rgb_left_extractor = Node(
        package='ros2bag_extractor', executable='Comimg2jpg', name='rgb_left_extractor', output='screen',
        parameters=[{
            'folder': PythonExpression(["'", LaunchConfiguration('folder'), LaunchConfiguration('rgb_left_folder'), "'"]),
            'topic': LaunchConfiguration('rgb_left_compressed_topic'), 'bag': LaunchConfiguration('bag'),
            'start_time': LaunchConfiguration('start_time'), 'end_time': LaunchConfiguration('end_time')
        }]
    )

    rgb_right_extractor = Node(
        package='ros2bag_extractor', executable='Comimg2jpg', name='rgb_right_extractor', output='screen',
        parameters=[{
            'folder': PythonExpression(["'", LaunchConfiguration('folder'), LaunchConfiguration('rgb_right_folder'), "'"]),
            'topic': LaunchConfiguration('rgb_right_compressed_topic'), 'bag': LaunchConfiguration('bag'),
            'start_time': LaunchConfiguration('start_time'), 'end_time': LaunchConfiguration('end_time')
        }]
    )

    range_image_extractor = Node(
        package='ros2bag_extractor', executable='img2jpg', name='range_image_extractor', output='screen',
        parameters=[{
            'folder': PythonExpression(["'", LaunchConfiguration('folder'), LaunchConfiguration('range_image_folder'), "'"]),
            'topic': LaunchConfiguration('range_image_topic'), 'bag': LaunchConfiguration('bag'),
            'start_time': LaunchConfiguration('start_time'), 'end_time': LaunchConfiguration('end_time')
        }]
    )

    reflec_image_extractor = Node(
        package='ros2bag_extractor', executable='img2jpg', name='reflec_image_extractor', output='screen',
        parameters=[{
            'folder': PythonExpression(["'", LaunchConfiguration('folder'), LaunchConfiguration('reflec_image_folder'), "'"]),
            'topic': LaunchConfiguration('reflec_image_topic'), 'bag': LaunchConfiguration('bag'),
            'start_time': LaunchConfiguration('start_time'), 'end_time': LaunchConfiguration('end_time')
        }]
    )

    ouster_extractor = Node(
        package='ros2bag_extractor', executable='pc2bin', name='ouster_extractor', output='screen',
        parameters=[{
            'folder': PythonExpression(["'", LaunchConfiguration('folder'), LaunchConfiguration('pointcloud_folder'), "'"]),
            'topic': LaunchConfiguration('pointcloud_topic'), 'bag': LaunchConfiguration('bag'),
            'lidar_type': LaunchConfiguration('lidar_type'),
            'start_time': LaunchConfiguration('start_time'), 'end_time': LaunchConfiguration('end_time')
        }]
    )

    imu_extractor = Node(
        package='ros2bag_extractor', executable='imu2txt', name='imu_extractor', output='screen',
        parameters=[{
            'folder': PythonExpression(["'", LaunchConfiguration('folder'), LaunchConfiguration('imu_folder'), "'"]),
            'topic': LaunchConfiguration('imu_topic'), 'bag': LaunchConfiguration('bag'),
            'start_time': LaunchConfiguration('start_time'), 'end_time': LaunchConfiguration('end_time')
        }]
    )

    imu_extractor_ouster = Node(
        package='ros2bag_extractor', executable='imu2txt', name='imu_extractor_ouster', output='screen',
        parameters=[{
            'folder': PythonExpression(["'", LaunchConfiguration('folder'), LaunchConfiguration('imu_folder_ouster'), "'"]),
            'topic': LaunchConfiguration('imu_topic_ouster'), 'bag': LaunchConfiguration('bag'),
            'start_time': LaunchConfiguration('start_time'), 'end_time': LaunchConfiguration('end_time')
        }]
    )

    return LaunchDescription([
        bag_arg, folder_arg,
        rgb_left_compressed_topic, rgb_right_compressed_topic,
        range_image_topic, reflec_image_topic, pointcloud_topic,
        imu_topic, imu_topic_ouster, lidar_type,
        rgb_left_folder, rgb_right_folder, range_image_folder, reflec_image_folder,
        pointcloud_folder, imu_folder, imu_folder_ouster,
        start_time, end_time,
        create_dirs,
        rgb_left_extractor, rgb_right_extractor,
        range_image_extractor, reflec_image_extractor,
        ouster_extractor, imu_extractor, imu_extractor_ouster
    ])

