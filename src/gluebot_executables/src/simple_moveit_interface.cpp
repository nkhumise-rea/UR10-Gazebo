#include <memory>
#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.hpp>

void move_robot(const std::shared_ptr<rclcpp::Node> node, float value)
{
    RCLCPP_INFO(rclcpp::get_logger("rclcpp"),"Received value: %.2f", value);
    float pi = 3.141592653589793;
    
    auto robot_move_group = moveit::planning_interface::MoveGroupInterface(node,"robot"); //move_group
    auto gripper_move_group = moveit::planning_interface::MoveGroupInterface(node,"gripper"); //move_group

    //set_desired_positions
    std::vector<double> robot_joint_goal {pi, -pi/2, pi/2, -pi/2, -pi/2, 0.0}; //{shoulder_pan_joint, shoulder_lift_joint, elbow_joint, wrist_1_joint, wrist_2_joint, wrist_3_joint}
    std::vector<double> gripper_joint_goal {value,value,value,value,-value,-value}; //{left_knuckle_joint,right_knuckle_joint,left_inner_knuckle_joint,right_inner_knuckle_joint,left_finger_tip_joint,right_finger_tip_joint}

    bool robot_within_bounds = robot_move_group.setJointValueTarget(robot_joint_goal); 
    bool gripper_within_bounds = gripper_move_group.setJointValueTarget(gripper_joint_goal); 

    if(!robot_within_bounds || !gripper_within_bounds){
        RCLCPP_WARN(rclcpp::get_logger("rclcpp"),"Target joint position were outside limits!");
        return;
    }

    moveit::planning_interface::MoveGroupInterface::Plan robot_plan;
    moveit::planning_interface::MoveGroupInterface::Plan gripper_plan;

    bool robot_plan_success = (robot_move_group.plan(robot_plan) == moveit::core::MoveItErrorCode::SUCCESS);
    bool gripper_plan_success = (gripper_move_group.plan(gripper_plan) == moveit::core::MoveItErrorCode::SUCCESS);

    if(robot_plan_success && gripper_plan_success){
        robot_move_group.move();
        gripper_move_group.move();
    }else{
        RCLCPP_ERROR(rclcpp::get_logger("rclcpp"),"One or more planners failed!"); //print_message
        return;    
    }

}

int main(int argc, char ** argv)
{
    rclcpp::init(argc,argv); //start ROS coms
    std::shared_ptr<rclcpp::Node> node = rclcpp::Node::make_shared("simple_moveit_interface"); //node
    
    float input_value = 0.0; //default_value
    if(argc >= 2){ //assign another value if it exists
        input_value = std::stof(argv[1]);
    }
    
    move_robot(node, input_value);
    rclcpp::shutdown();
    return 0;
}