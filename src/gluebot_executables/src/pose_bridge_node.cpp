#include <gz/transport/Node.hh>
#include <gz/msgs/pose_v.pb.h>

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>

class PoseBridgeNode : public rclcpp::Node //use Node_object
{
public:
    //node_name + variable_initialization
    PoseBridgeNode() : Node("pose_bridge_node") //node_name
    {
        //create_publisher
        publisher = this->create_publisher<geometry_msgs::msg::PoseStamped>(
            "/target_pose", //topic_name
            10//Q_size -> buffer_size
        );
        RCLCPP_INFO(this->get_logger(),"Pose Bridge Node started!"); //print_message

        if(!gz_node_.Subscribe("/world/empty/pose/info",&PoseBridgeNode::publishPose, this)){
            RCLCPP_ERROR(this->get_logger(),"Failed to subscribe to /world/empty/pose/info");
        }
    }

    ~PoseBridgeNode() noexcept override;
    
private:
    //create
    void publishPose(const gz::msgs::Pose_V &msg)
    {
        for(const auto &pose : msg.pose()){
            if(pose.name() == "throwing_object"){
                geometry_msgs::msg::PoseStamped track_pose;
                track_pose.header.frame_id = "";
                track_pose.header.stamp = this->now();

                track_pose.pose.position.x = pose.position().x();
                track_pose.pose.position.y = pose.position().y();
                track_pose.pose.position.z = pose.position().z() + 0.09; //safe_from_ground

                track_pose.pose.orientation.x = pose.orientation().x();
                track_pose.pose.orientation.y = pose.orientation().y();
                track_pose.pose.orientation.z = pose.orientation().z();
                track_pose.pose.orientation.w = pose.orientation().w();

                publisher ->publish(track_pose);
                break;
            }
        } 
    }

    //declare_publisher
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr publisher;

    //create_&_declare_transport_node
    gz::transport::Node gz_node_;
  
}; //class PoseBridgeNode

PoseBridgeNode::~PoseBridgeNode() noexcept
{}

int main(int argc, char **argv){
    //start ROS coms
    rclcpp::init(argc, argv);

    // auto target_follower = std::make_shared<MoveItFollowTarget>();

    // // declare single threaded executor for move_group node
    // rclcpp::executors::SingleThreadedExecutor executor;
    // executor.add_node(target_follower);
    // executor.spin();

    //create_node
    auto node = std::make_shared<PoseBridgeNode>();

    //spin_function
    rclcpp::spin(node);

    //end ROS coms
    rclcpp::shutdown();
    return 0;
}