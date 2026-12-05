#ifndef TFS__MONITOR_H
#define TFS__MONITOR_H

#include <rclcpp/rclcpp.hpp>
#include <functional>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>

class Listener_tf : public rclcpp::Node
{
    public:
    Listener_tf();

    private:
    std::shared_ptr<tf2_ros::Buffer> buffer_;
    std::shared_ptr<tf2_ros::TransformListener> listener_;
    rclcpp::TimerBase::SharedPtr timer_;

    void do_itt();
};



#endif