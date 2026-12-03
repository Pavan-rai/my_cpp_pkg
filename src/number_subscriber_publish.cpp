#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/int64.hpp"

using namespace std::chrono_literals;
using namespace std::placeholders;

class NumberSubscriberPublishNode : public rclcpp::Node
{
public:
    NumberSubscriberPublishNode(): Node("number_subscriber_publish"), counter_(0)
    {   
        counter_publisher_ = this->create_publisher<example_interfaces::msg::Int64>("number_count", 10);
        subscriber_ = this->create_subscription<example_interfaces::msg::Int64>("number_",10,
        std::bind(&NumberSubscriberPublishNode::callbackNumber,this,_1));
        RCLCPP_INFO(this->get_logger(),"Number Subscriber has been started.");
    }
private:
    void callbackNumber(const example_interfaces::msg::Int64::SharedPtr msg)
    {
        
        counter_ += msg->data;
        auto newMsg = example_interfaces::msg::Int64();
        newMsg.data = counter_;
        RCLCPP_INFO(this->get_logger(),"%ld",newMsg.data);
        counter_publisher_->publish(newMsg);

    }
    
    std::int64_t counter_;
    rclcpp::Subscription<example_interfaces::msg::Int64>::SharedPtr subscriber_;
    rclcpp::Publisher<example_interfaces::msg::Int64>::SharedPtr counter_publisher_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc,argv);
    auto node = std::make_shared<NumberSubscriberPublishNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
