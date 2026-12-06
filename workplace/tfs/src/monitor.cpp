#include <tfs/monitor.h>

Listener_tf::Listener_tf() : Node("21st_greatest_tree")
{
    buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
    listener_ = std::make_shared<tf2_ros::TransformListener>((*buffer_));
    timer_ = this->create_wall_timer(std::chrono::seconds(1), std::bind(&Listener_tf::do_itt, this));
}

void Listener_tf::do_itt()
{
    try
    {
        auto ty = buffer_->lookupTransform("base_link", "laser", this->now());//监听的节点
        //提取消息中的位置信息
        auto t = ty.transform.translation;
        auto r = ty.transform.rotation;
        RCLCPP_INFO(this->get_logger(), "translation: x: %.2f, y: %.2f, z: %.2f", t.x, t.y, t.z);
        RCLCPP_INFO(this->get_logger(), "rotation: x: %.2f, y: %.2f, z: %.2f, w: %.2f", r.x, r.y, r.z, r.w);
    }
    catch(const tf2::TransformException & ex)
    {
        RCLCPP_WARN(this->get_logger(), "%s", ex.what());//防止未发布节点引发的报错
    }
}

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Listener_tf>());
    rclcpp::shutdown();
    return 0;
}
