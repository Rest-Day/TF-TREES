#ifndef TFS__PUBLISHER_H
#define TFS__PUBLISHER_H

#include <cstdlib>
#include <rclcpp/rclcpp.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_ros/transform_broadcaster.h>
#include <functional>
#include <memory>
#include <turtlesim/msg/pose.hpp>

class Baselinker : public rclcpp::Node
{
    public:
    Baselinker();

    private:
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr pose_sub_;//把turtle的位置信息转换成tf信息
    std::shared_ptr<tf2_ros::TransformBroadcaster> broadcast_;
    rclcpp::TimerBase::SharedPtr timer_;

    void subturtle(const turtlesim::msg::Pose::SharedPtr msg);
    void publish_tf();

    float x_, y_, t_;
    bool get_pose_;
};

#endif