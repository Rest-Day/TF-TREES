#include <tfs/publisher.h>

Baselinker::Baselinker() : rclcpp::Node("publisher")
{
    x_ = 0.0F;
    y_ = 0.0F;
    t_ = 0.0F;
    get_pose_ = false;
    broadcast_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);
    pose_sub_ = this->create_subscription<turtlesim::msg::Pose>("turtle1/pose", 10, std::bind(&Baselinker::subturtle, this, std::placeholders::_1));
    timer_ = this->create_wall_timer(std::chrono::milliseconds(100), std::bind(&Baselinker::publish_tf, this));
}

//提取turtle话题中的位置信息
void Baselinker::subturtle(const turtlesim::msg::Pose::SharedPtr msg)
{
    x_ = msg->x;
    y_ = msg->y;
    t_ = msg->theta;
    get_pose_ = true;
}

void Baselinker::publish_tf()
{
    geometry_msgs::msg::TransformStamped t;
    t.header.stamp = this->now();
    t.header.frame_id = "world";
    t.child_frame_id = "turtle1";

    //位置和角度转换变成turtle的位置
    t.transform.translation.x = x_;
    t.transform.translation.y = y_;
    t.transform.translation.z = 0.0F;

    tf2::Quaternion q;
    q.setRPY(0, 0, t_);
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