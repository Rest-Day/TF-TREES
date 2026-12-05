#include <tfs/static_publisher.h>

Baselinker::Baselinker(char * argv[]) : rclcpp::Node("static_publisher")
{
    broadcast_ = std::make_shared<tf2_ros::StaticTransformBroadcaster>(this);
    publish_static_tf(argv);
}

void Baselinker::publish_static_tf(char * argv[])
{
    geometry_msgs::msg::TransformStamped t;
    t.header.stamp = this->now();
    t.header.frame_id = argv[7];
    t.child_frame_id = argv[8];

    t.transform.translation.x = atof(argv[1]);
    t.transform.translation.y = atof(argv[2]);
    t.transform.translation.y = atof(argv[2]);

    tf2::Quaternion q;
    q.setRPY(atof(argv[4]), atof(argv[5]), atof(argv[6]));
    t.transform.rotation.x = q.x();
    t.transform.rotation.y = q.y();
    t.transform.rotation.z = q.z();
    t.transform.rotation.w = q.w();

    broadcast_ ->sendTransform(t);
}