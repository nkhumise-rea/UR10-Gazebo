#include <geometry_msgs/msg/pose_stamped.hpp>
#include <moveit/move_group_interface/move_group_interface.hpp>
#include <rclcpp/qos.hpp>
#include <rclcpp/rclcpp.hpp>

//constant_variable
const std::string MOVE_GROUP = "robot";

class MoveItFollowTarget : public rclcpp::Node //creates_node
{
public:
    MoveItFollowTarget(); //constructor

    //move_group_interface for robot
    moveit::planning_interface::MoveGroupInterface move_group_;

    //subscriber for target pose
    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr target_pose_sub_;

    //target pose used to detect changes
    geometry_msgs::msg::Pose previous_target_pose_;

private:
    //callback that plans & executes trajectory for each target pose
    void target_pose_callback(const geometry_msgs::msg::PoseStamped::ConstSharedPtr msg);
}; //class MoveItFollowTarget

//Implementation
MoveItFollowTarget::MoveItFollowTarget() : Node("moveit_follow_target"), //call base_constructor
                                           move_group_(std::shared_ptr<rclcpp::Node>(std::move(this)), MOVE_GROUP) //initialize move_group interfaces
{
    RCLCPP_INFO(this->get_logger(),"Initializing Class: MoveIt Follow Target...");
    
    //use upper joint velocity & acceleration limits
    this->move_group_.setMaxAccelerationScalingFactor(0.8); //1.0
    this->move_group_.setMaxVelocityScalingFactor(0.8); //1.0

    //subscribe to target pose
    target_pose_sub_ = this->create_subscription<geometry_msgs::msg::PoseStamped>(
        "/target_pose", 
        rclcpp::QoS(1), 
        std::bind(&MoveItFollowTarget::target_pose_callback, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(),"Initialization successful.");
}

void MoveItFollowTarget::target_pose_callback(const geometry_msgs::msg::PoseStamped::ConstSharedPtr msg)
{
    //return if target pose is unchanged
    if(msg->pose == previous_target_pose_){
        return;
    }

    RCLCPP_INFO(this->get_logger(),"Target pose has changed. Planning & executing...");
    
    //plan & execute motion
    this->move_group_.setPoseTarget(msg->pose);
    this->move_group_.move();

    //update for next callback
    previous_target_pose_ = msg->pose;
}

int main(int argc, char **argv){
    //start ROS coms
    rclcpp::init(argc, argv);

    auto target_follower = std::make_shared<MoveItFollowTarget>();

    // declare single threaded executor for move_group node
    rclcpp::executors::SingleThreadedExecutor executor;
    executor.add_node(target_follower);
    executor.spin();

    //end ROS coms
    rclcpp::shutdown();
    return 0;
}