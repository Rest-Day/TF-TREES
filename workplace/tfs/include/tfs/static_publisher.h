#ifndef TFS__STATIC_PPUBLISHER.H
#define TFS__STATIC_PPUBLISHER.H

#include <cstdlib>
#include <rclcpp/rclcpp.hpp>
#include <tf2_ros/static_transform_broadcaster.h>
#include <tf2/LinearMath/Quaternion.h>

class Baselinker : public rclcpp::Node
{
    public:
    Baselinker(char * argv[]);

    private:
    std::shared_ptr<tf2_ros::StaticTransformBroadcaster> broadcast_;
    void publish_static_tf(char * argv[]);
};


#endif