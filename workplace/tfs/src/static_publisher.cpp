#include <tfs/static_publisher.h>

Baselinker::Baselinker() : rclcpp::Node("static_publisher")
{
    broadcast_ = std::make_shared<tf2_ros::StaticTransformBroadcaster>(this);
    publish_static_tf();
}

void Baselinker::publish_static_tf()
{
    geometry_msgs::msg::TransformStamped t;
    t.header.stamp = this->now();
    t.header.frame_id = "base_link";//父节点
    t.child_frame_id = "laser";//子节点

    //位置转换
    t.transform.translation.x = 0.35;
    t.transform.translation.y = 0;
    t.transform.translation.z = 0.18;

    //角度转换
    tf2::Quaternion q;
    q.setRPY(0, 0.1745, 0);
    t.transform.rotation.x = q.x();
    t.transform.rotation.y = q.y();
    t.transform.rotation.z = q.z();
    t.transform.rotation.w = q.w();

    broadcast_ ->sendTransform(t);
}

int main (int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Baselinker>());
    rclcpp::shutdown();
    return 0;
}