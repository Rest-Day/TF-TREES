#ifndef TFS__STATIC_PPUBLISHER_H
#define TFS__STATIC_PPUBLISHER_H

#include <cstdlib>
#include <rclcpp/rclcpp.hpp>
#include <tf2_ros/static_transform_broadcaster.h>
#include <tf2/LinearMath/Quaternion.h>

class Baselinker : public rclcpp::Node
{
    public:
    Baselinker();

    private:
    std::shared_ptr<tf2_ros::StaticTransformBroadcaster> broadcast_;//静态tf节点的消息
    void publish_static_tf();
};


#endif