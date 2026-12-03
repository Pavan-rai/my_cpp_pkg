#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/int64.hpp"

using namespace std::chrono_literals;

class NumberPublisherNode : public rclcpp::Node
{
public:
    NumberPublisherNode() : Node("number_publisher"), number_(2)
    {
        publisher_ = this->create_publisher<example_interfaces::msg::Int64>("number_",10);
        timer_ = this->create_wall_timer(0.5s, std::bind(&NumberPublisherNode::publishNumber,this));
        RCLCPP_INFO(this->get_logger(),"Number publisher station has been started.");

    }

private:

    void publishNumber()
    {
        auto msg = example_interfaces::msg::Int64();
        msg.data = number_;
        // RCLCPP_INFO(this->get_logger(),"Number publisher station has published number : "+number_);
        // RCLCPP_INFO(this->get_logger(),"Publishing: %ld",number_);
        publisher_->publish(msg);
        // number_++;
    }

    std::int64_t number_ ;
    rclcpp::Publisher<example_interfaces::msg::Int64>::SharedPtr publisher_;
    rclcpp:: TimerBase :: SharedPtr timer_;

};

int main(int argc, char **argv){
    rclcpp::init(argc,argv);
    auto node = std::make_shared<NumberPublisherNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}