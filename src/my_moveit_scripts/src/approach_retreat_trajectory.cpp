#include <moveit/move_group_interface/move_group_interface.hpp>
#include <moveit/planning_scene_interface/planning_scene_interface.hpp>


#include <moveit_msgs/msg/display_robot_state.hpp>
#include <moveit_msgs/msg/display_trajectory.hpp>


#include <chrono>
#include <cmath>
#include <memory>
#include <thread>
#include <vector>

// program variables
static const rclcpp::Logger LOGGER = rclcpp::get_logger("move_group_node");
static const std::string PLANNING_GROUP_ROBOT = "robot";
static const std::string PLANNING_GROUP_GRIPPER = "gripper";


class ApproachRetreatTrajectory{
public:

    ApproachRetreatTrajectory(rclcpp::Node::SharedPtr base_node_) : base_node_(base_node_){//class_constructor
        RCLCPP_INFO(LOGGER,"Initializing Class: Approach Retreat Trajectory...");
        
        //configure node options
        rclcpp::NodeOptions node_options; //declares "node_options" as type "rclcpp::NodeOptions"

        //auto-declare node_options parameters from overrides [YAML file]
        node_options.automatically_declare_parameters_from_overrides(true);

        //initialize move_group node
        move_group_node_ = rclcpp::Node::make_shared("move_group_node", node_options);

        //start move_group_node in a new executor thread and spin it
        executor_.add_node(move_group_node_);
        std::thread([this](){
            this->executor_.spin();
        }).detach();

        //initialize move_group interfaces
        move_group_robot_ = std::make_shared<MoveGroupInterface>(move_group_node_,PLANNING_GROUP_ROBOT);
        move_group_gripper_ = std::make_shared<MoveGroupInterface>(move_group_node_,PLANNING_GROUP_GRIPPER);

        //get initial state of robot & gripper
        joint_model_group_robot_ = move_group_robot_->getCurrentState()->getJointModelGroup(PLANNING_GROUP_ROBOT);
        joint_model_group_gripper_ = move_group_gripper_->getCurrentState()->getJointModelGroup(PLANNING_GROUP_GRIPPER);

        // print out basic system information [robot]
        RCLCPP_INFO(LOGGER, "Planning Frame: %s", move_group_robot_->getPlanningFrame().c_str());
        RCLCPP_INFO(LOGGER, "End Effector Link: %s", move_group_robot_->getEndEffectorLink().c_str());
        RCLCPP_INFO(LOGGER, "Available Planning Groups:");
        std::vector<std::string> group_names = move_group_robot_->getJointModelGroupNames();
        // more efficient method than std::copy() method used in the docs
        for (long unsigned int i = 0; i < group_names.size(); i++) {
            RCLCPP_INFO(LOGGER, "Group %ld: %s", i, group_names[i].c_str());
        }

        // get current state of robot & gripper
        current_state_robot_ = move_group_robot_->getCurrentState(10);
        current_state_robot_->copyJointGroupPositions(joint_model_group_robot_,joint_group_positions_robot_);
        current_state_gripper_ = move_group_gripper_->getCurrentState(10);
        current_state_gripper_->copyJointGroupPositions(joint_model_group_gripper_,joint_group_positions_gripper_);


        // check whether start_state is within bounds
        gripper_joint_names_ = joint_model_group_gripper_->getVariableNames();
        
        if(!current_state_gripper_->satisfiesBounds(joint_model_group_gripper_)){
            RCLCPP_ERROR(LOGGER, "Gripper start state is out of bounds");
            
            for(long unsigned int i = 0; i < gripper_joint_names_.size(); ++i){
                RCLCPP_INFO(LOGGER, "%s = %+0.3f",
                    gripper_joint_names_[i].c_str(),
                    joint_group_positions_gripper_[i]);
            }
            return; //break
        }else{
            RCLCPP_INFO(LOGGER, "Gripper start state is in bounds");
        }
            
        //set start state of robot & gripper to current state
        move_group_robot_->setStartStateToCurrentState();
        move_group_gripper_->setStartStateToCurrentState();

        //indicate initialization
        RCLCPP_INFO(LOGGER,"Class Initialized: Approach Retreat Trajectory");
    }

    ~ApproachRetreatTrajectory(){ //class_destructor
        //indicate termination
        RCLCPP_INFO(LOGGER,"Class Terminated: Approach Retreat Trajectory"); 
    }

    void execute_trajectory_plan(){ //planning-&-executing function
        RCLCPP_INFO(LOGGER,"Planning and Executing Approach Retreat Trajectory..."); 

        //=== robot to 'home' position ===
        RCLCPP_INFO(LOGGER, "Going to Home Position...");
        RCLCPP_INFO(LOGGER, "Preparing Joint Value Trajectory...");
        //setup_joint_value_target(+3.1416,-1.5708,+1.5708,-1.5708,-1.5708,+0.0000);
        setup_joint_value_target(-3.1416,-2.1708,+1.5708,-1.5708,-1.5708,+0.0000);
                
        // plan and execute the trajectory
        RCLCPP_INFO(LOGGER, "Planning Joint Value Trajectory...");
        plan_trajectory_kinematics();

        RCLCPP_INFO(LOGGER, "Executing Joint Value Trajectory...");
        execute_trajectory_kinematics();

        RCLCPP_INFO(LOGGER,"Robot Home Position");

        //wait for few seconds
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));

        //=== robot to 'pregrasp' position ===
        RCLCPP_INFO(LOGGER, "Going to Pregrasp Position...");
        RCLCPP_INFO(LOGGER, "Preparing Goal Pose Trajectory...");
        setup_goal_pose_target(-0.750, +0.132, +0.264, -1.000, +0.000, +0.0000, +0.0000);
        // setup_goal_pose_target(+0.80, +0.17, +0.28, -1.000, +0.000, +0.0000, +0.0000);
        
        // plan and execute the trajectory
        RCLCPP_INFO(LOGGER, "Planning Goal Pose Trajectory...");
        plan_trajectory_kinematics();
        
        RCLCPP_INFO(LOGGER, "Executing Goal Pose Trajectory...");
        execute_trajectory_kinematics();

        RCLCPP_INFO(LOGGER,"Robot PreGrasp Position");

        //wait for few seconds
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));

        //=== open the gripper ===
        RCLCPP_INFO(LOGGER,"Opening Gripper...");

        //setup gripper joint value
        RCLCPP_INFO(LOGGER,"Preparing Gripper Value...");
        setup_joint_value_gripper(+0.0000);
        // setup_joint_value_gripper(+0.3000);
        
        //plan and execute the trajectory
        RCLCPP_INFO(LOGGER,"Planning Gripper Action...");
        plan_trajectory_gripper();

        RCLCPP_INFO(LOGGER,"Executing Gripper Action...");
        execute_trajectory_gripper();

        RCLCPP_INFO(LOGGER,"Gripper Opened");

        //wait for few seconds
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));

        //=== Approaching ===
        RCLCPP_INFO(LOGGER, "Approaching...");
        RCLCPP_INFO(LOGGER, "Preparing Goal Pose Trajectory...");
        setup_goal_pose_target(-0.750, +0.132, 
                                (target_pose_robot_.position.z - delta_), 
                               -1.000, +0.000, +0.0000, +0.0000);
        
        // plan and execute the trajectory
        RCLCPP_INFO(LOGGER, "Planning Goal Pose Trajectory...");
        plan_trajectory_kinematics();
        
        RCLCPP_INFO(LOGGER, "Executing Goal Pose Trajectory...");
        execute_trajectory_kinematics();

        RCLCPP_INFO(LOGGER,"Robot Grasp Position");

        //wait for few seconds
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        //=== close the gripper ===
        RCLCPP_INFO(LOGGER,"Closing Gripper...");

        //setup gripper joint value
        RCLCPP_INFO(LOGGER,"Preparing Gripper Value...");
        setup_joint_value_gripper(+0.520); //+0.450
        
        //plan and execute the trajectory
        RCLCPP_INFO(LOGGER,"Planning Gripper Action...");
        plan_trajectory_gripper();

        RCLCPP_INFO(LOGGER,"Executing Gripper Action...");
        execute_trajectory_gripper();

        RCLCPP_INFO(LOGGER,"Gripper Closed");

        //wait for few seconds
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));

        //=== Retreating ===
        RCLCPP_INFO(LOGGER, "Retreating...");
        RCLCPP_INFO(LOGGER, "Preparing Goal Pose Trajectory...");
        setup_goal_pose_target(-0.750, +0.132, 
                                (target_pose_robot_.position.z + delta_), 
                               -1.000, +0.000, +0.0000, +0.0000);
        
        // plan and execute the trajectory
        RCLCPP_INFO(LOGGER, "Planning Goal Pose Trajectory...");
        plan_trajectory_kinematics();
        
        RCLCPP_INFO(LOGGER, "Executing Goal Pose Trajectory...");
        execute_trajectory_kinematics();

        RCLCPP_INFO(LOGGER,"Robot PreGrasp Position");

        //=== robot to 'home' position ===
        RCLCPP_INFO(LOGGER, "Going to Home Position...");
        RCLCPP_INFO(LOGGER, "Preparing Joint Value Trajectory...");
        setup_joint_value_target(-3.1416,-2.1708,+1.5708,-1.5708,-1.5708,+0.0000);
        
        // plan and execute the trajectory
        RCLCPP_INFO(LOGGER, "Planning Joint Value Trajectory...");
        plan_trajectory_kinematics();

        RCLCPP_INFO(LOGGER, "Executing Joint Value Trajectory...");
        execute_trajectory_kinematics();

        RCLCPP_INFO(LOGGER,"Robot Home Position");

        //last remark
        RCLCPP_INFO(LOGGER,"Approach Retreat Trajectory Execution Complete");    
    }

private:
 // using shorthand for lengthy class references
 using MoveGroupInterface = moveit::planning_interface::MoveGroupInterface;
 using JointModelGroup = moveit::core::JointModelGroup;
 using RobotStatePtr = moveit::core::RobotStatePtr;
 using Plan = MoveGroupInterface::Plan;
 using Pose = geometry_msgs::msg::Pose;

 // declare rclcpp base node class
 rclcpp::Node::SharedPtr base_node_;


 // declare move_group node
 rclcpp::Node::SharedPtr move_group_node_;


 // declare single threaded executor for move_group node
 rclcpp::executors::SingleThreadedExecutor executor_;


 // declare move_group_interface variables for robot & gripper
 std::shared_ptr<MoveGroupInterface> move_group_robot_;
 std::shared_ptr<MoveGroupInterface> move_group_gripper_;

 // declare joint_model_group for robot & gripper
 const JointModelGroup *joint_model_group_robot_;
 const JointModelGroup *joint_model_group_gripper_;

 // declare trajectory planning variables for robot & gripper
 std::vector<double> joint_group_positions_robot_;
 std::vector<double> joint_group_positions_gripper_;
 RobotStatePtr current_state_robot_;
 RobotStatePtr current_state_gripper_;
 Plan kinematics_trajectory_plan_;
 Plan gripper_trajectory_plan_;
 Pose target_pose_robot_;
 bool plan_success_robot_ = false;
 bool plan_success_gripper_ = false;
 float delta_ = 0.03;//0.060; //meters

 //testing for joint_limits
 std::vector<std::string> gripper_joint_names_;

 // set the joint values for each joint of robot arm
 void setup_joint_value_target(float angle0, float angle1, float angle2,
                               float angle3, float angle4, float angle5) {
   joint_group_positions_robot_[0] = angle0; // Shoulder Pan
   joint_group_positions_robot_[1] = angle1; // Shoulder Lift
   joint_group_positions_robot_[2] = angle2; // Elbow
   joint_group_positions_robot_[3] = angle3; // Wrist 1
   joint_group_positions_robot_[4] = angle4; // Wrist 2
   joint_group_positions_robot_[5] = angle5; // Wrist 3
   move_group_robot_->setJointValueTarget(joint_group_positions_robot_);
 }

 // set the pose values for end effector of robot arm
 void setup_goal_pose_target(float pos_x, float pos_y, float pos_z,
                              float quat_x, float quat_y, float quat_z,
                              float quat_w) {
    target_pose_robot_.position.x = pos_x;
    target_pose_robot_.position.y = pos_y;
    target_pose_robot_.position.z = pos_z;
    target_pose_robot_.orientation.x = quat_x;
    target_pose_robot_.orientation.y = quat_y;
    target_pose_robot_.orientation.z = quat_z;
    target_pose_robot_.orientation.w = quat_w;
    move_group_robot_->setPoseTarget(target_pose_robot_);
  }

 //set joint value for gripper
 void setup_joint_value_gripper(float angle){
    joint_group_positions_gripper_[2] = angle; //robotiq_85_left_knuckle_joint
    bool gripper_within_bounds = move_group_gripper_->setJointValueTarget(joint_group_positions_gripper_);
    
    if(!gripper_within_bounds){
        RCLCPP_WARN(rclcpp::get_logger("rclcpp"),"Gripper joint position were outside limits!"); //print_message
        return;
    }
}

 // plan robot trajectory to target 
 void plan_trajectory_kinematics() {
    plan_success_robot_ = (move_group_robot_->plan(kinematics_trajectory_plan_) ==
                           moveit::core::MoveItErrorCode::SUCCESS);
 }

 //plan gripper trajectory to target 
 void plan_trajectory_gripper(){
    plan_success_gripper_ = (move_group_gripper_->plan(gripper_trajectory_plan_) == 
                             moveit::core::MoveItErrorCode::SUCCESS);
 }

 //execute planned robot trajectory
 void execute_trajectory_kinematics() {
    if(plan_success_robot_){
        move_group_robot_->execute(kinematics_trajectory_plan_);
        RCLCPP_INFO(LOGGER, "Robot Trajectory Success !");
    }else{
        RCLCPP_INFO(LOGGER, "Robot Trajectory Failed !");
    }
 }

 //execute planned gripper trajectory
 void execute_trajectory_gripper(){
    if(plan_success_gripper_){
        move_group_gripper_->execute(gripper_trajectory_plan_);
        RCLCPP_INFO(LOGGER,"Gripper Trajectory Success!");
    }else{
        RCLCPP_INFO(LOGGER,"Gripper Trajectory Failed!");
    }
 }

}; //class ApproachRetreatTrajectory

int main(int argc, char **argv){
    //start ROS coms
    rclcpp::init(argc, argv);

    //initialize node [named "approach_retreat_trajectory"]
    std::shared_ptr<rclcpp::Node> base_node = std::make_shared<rclcpp::Node>("approach_retreat_trajectory");

    //instantiate class
    ApproachRetreatTrajectory approach_retreat_trajectory_node(base_node);

    //execute trajecory plan
    approach_retreat_trajectory_node.execute_trajectory_plan();

    //end ROS coms
    rclcpp::shutdown();

    return 0;
}
// End of Code