#include <moveit/move_group_interface/move_group_interface.hpp>
#include <moveit/planning_scene_interface/planning_scene_interface.hpp>


#include <moveit_msgs/msg/display_robot_state.hpp>
#include <moveit_msgs/msg/display_trajectory.hpp>


#include <chrono>
#include <cmath>
#include <memory>
#include <thread>
#include <vector>

#include <future>
#include <grasping_msgs/action/find_graspable_objects.hpp>
#include <rclcpp_action/client.hpp>
// #include <rclcpp/rclcpp.hpp>
// #include <rclcpp_action/rclcpp_action.hpp>

#include <gz/transport/Node.hh>
#include <gz/msgs/empty.pb.h>

// program variables
static const rclcpp::Logger LOGGER = rclcpp::get_logger("move_group_node");
static const std::string PLANNING_GROUP_ROBOT = "robot";
static const std::string PLANNING_GROUP_GRIPPER = "gripper";

//shorthand
using FindGraspableObjects = grasping_msgs::action::FindGraspableObjects;
using GoalHandleFind = rclcpp_action::ClientGoalHandle<FindGraspableObjects>;

class PerceptionPickNPlace{


public:
    //create sharedpoint of node
    PerceptionPickNPlace(rclcpp::Node::SharedPtr base_node_) : base_node_(base_node_){//class_constructor
        RCLCPP_INFO(LOGGER,"Initializing Class: Perception-Pick-n-Place...");
        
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

        //set start state of robot & gripper to current state
        move_group_robot_->setStartStateToCurrentState();
        move_group_gripper_->setStartStateToCurrentState();

        // Setup actionlib client
        client_ = rclcpp_action::create_client<FindGraspableObjects>(base_node_,"find_objects");

        // Setup Gazebo Transport publishers
        gazebo_left_attach_publisher = gazebo_node.Advertise<gz::msgs::Empty>("/attach_grasp/left_gripper_finger");
        gazebo_left_detach_publisher = gazebo_node.Advertise<gz::msgs::Empty>("/detach_grasp/left_gripper_finger");
        gazebo_right_attach_publisher = gazebo_node.Advertise<gz::msgs::Empty>("/attach_grasp/right_gripper_finger");
        gazebo_right_detach_publisher = gazebo_node.Advertise<gz::msgs::Empty>("/detach_grasp/right_gripper_finger");
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); //ensure setup is good

        //check whether connection to topics
        // xxxxxx

        //indicate initialization
        RCLCPP_INFO(LOGGER,"Class Initialized: Perception-Pick-n-Place");

        // //send_action_goal
        // send_goal();
    }

    ~PerceptionPickNPlace(){ //class_destructor
        //indicate termination
        RCLCPP_INFO(LOGGER,"Class Terminated: Perception-Pick-n-Place"); 
    }

    bool is_goal_done() const { 
        return goal_done_; 
    }

    void send_goal(){ //send action goal

        // reset goal done variable to false
        goal_done_ = false;

        //check if action server is available
        if(!client_->wait_for_action_server()){
            RCLCPP_ERROR(LOGGER,"Action server not available after waiting");
            //rclcpp::shutdown();
            goal_done_ = true;
            return;
        }
        
        auto goal_msg = FindGraspableObjects::Goal();
        goal_msg.plan_grasps = false; //'{plan_grasps: false}'

        RCLCPP_INFO(LOGGER,"Sending goal to /find_objects...");

        auto send_goal_options = rclcpp_action::Client<FindGraspableObjects>::SendGoalOptions();
        send_goal_options.goal_response_callback = std::bind(&PerceptionPickNPlace::goal_response_callback,this, std::placeholders::_1);
        send_goal_options.result_callback = std::bind(&PerceptionPickNPlace::result_callback,this,std::placeholders::_1);
        client_->async_send_goal(goal_msg,send_goal_options);
        RCLCPP_INFO(LOGGER,"Goal sent to action server..."); 

    }

    void execute_trajectory_plan(){ //planning-&-executing function

        RCLCPP_INFO(LOGGER,"Planning and Executing Perception-Pick-n-Place..."); 

        //First detach item
        detach_item(); //dynamic_degrapping

        //wait for few seconds
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        //=== robot to 'home' position ===
        // RCLCPP_INFO(LOGGER, "Going to Home Position...");
        // RCLCPP_INFO(LOGGER, "Preparing Joint Value Trajectory...");
        // setup_joint_value_target(+3.1416,-1.5708,+1.5708,-1.5708,-1.5708,+0.0000);
        
        // // plan and execute the trajectory
        // RCLCPP_INFO(LOGGER, "Planning Joint Value Trajectory...");
        // plan_trajectory_kinematics();

        // RCLCPP_INFO(LOGGER, "Executing Joint Value Trajectory...");
        // execute_trajectory_kinematics();

        // RCLCPP_INFO(LOGGER,"Robot Home Position");

        //wait for few seconds
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        //=== robot to 'pregrasp' position ===
        RCLCPP_INFO(LOGGER, "Going to Pregrasp Position...");
        RCLCPP_INFO(LOGGER, "Preparing Goal Pose Trajectory...");
        setup_goal_pose_target(
            target_pose.position.x, 
            target_pose.position.y, 
            //target_pose.position.z + 0.22, 
            target_pose.position.z + 0.185, 
            -1.000, +0.000, +0.0000, +0.0000);
        //setup_goal_pose_target(-0.750, +0.132, 0.264, -1.000, +0.000, +0.0000, +0.0000);

        // plan and execute the trajectory
        RCLCPP_INFO(LOGGER, "Planning Goal Pose Trajectory...");
        plan_trajectory_kinematics();
        
        RCLCPP_INFO(LOGGER, "Executing Goal Pose Trajectory...");
        execute_trajectory_kinematics();

        RCLCPP_INFO(LOGGER,"Robot PreGrasp Position");

        //wait for few seconds
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        //=== Approaching ===
        RCLCPP_INFO(LOGGER, "Approaching...");
        RCLCPP_INFO(LOGGER, "Preparing Cartesian Trajectory...");
        setup_waypoints_target(+0.0000, +0.0000, -delta_);
        
        // plan and execute the trajectory
        RCLCPP_INFO(LOGGER, "Planning Cartesian Trajectory...");
        plan_trajectory_cartesian();
        
        RCLCPP_INFO(LOGGER, "Executing Cartesian Trajectory...");
        execute_trajectory_cartesian();

        RCLCPP_INFO(LOGGER,"Robot Grasp Position");

        //wait for few seconds
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        //=== close the gripper ===
        RCLCPP_INFO(LOGGER,"Closing Gripper...");

        //setup gripper joint value
        RCLCPP_INFO(LOGGER,"Preparing Gripper Value...");
        setup_joint_value_gripper(+0.38); //+0.520, 0.440, 0.330, 0.35, 375
        
        //plan and execute the trajectory
        RCLCPP_INFO(LOGGER,"Planning Gripper Action...");
        plan_trajectory_gripper();

        RCLCPP_INFO(LOGGER,"Executing Gripper Action...");
        execute_trajectory_gripper();
        attach_item(); //dynamic_gripping

        RCLCPP_INFO(LOGGER,"Gripper Closed");

        //wait for few seconds
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        // //Attach item after grasping
        // attach_item();

        // //wait for few seconds
        // std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        //testing
        // std::this_thread::sleep_for(std::chrono::milliseconds(5000));
        // //setup gripper joint value
        // RCLCPP_INFO(LOGGER,"Preparing Gripper Value...");
        // setup_joint_value_gripper(+0.0000);
        
        // //plan and execute the trajectory
        // RCLCPP_INFO(LOGGER,"Planning Gripper Action...");
        // plan_trajectory_gripper();

        // RCLCPP_INFO(LOGGER,"Executing Gripper Action...");
        // execute_trajectory_gripper();

        // RCLCPP_INFO(LOGGER,"Gripper Opened");
        //testing

        // //=== Retreating ===
        RCLCPP_INFO(LOGGER, "Retreating...");
        RCLCPP_INFO(LOGGER, "Preparing Cartesian Trajectory...");
        setup_waypoints_target(+0.0000, +0.0000, delta_);
        
        // plan and execute the trajectory
        RCLCPP_INFO(LOGGER, "Planning Cartesian Trajectory...");
        plan_trajectory_cartesian();
        
        RCLCPP_INFO(LOGGER, "Executing Cartesian Trajectory...");
        execute_trajectory_cartesian();

        RCLCPP_INFO(LOGGER,"Robot Grasp Position");

        // // //=== Drop-off Location
        // RCLCPP_INFO(LOGGER, "Going to Drop-off Position...");
        // RCLCPP_INFO(LOGGER, "Preparing Joint Value Trajectory...");
        // setup_joint_value_target(+1.5708,-1.5708,+1.5708,-1.5708,-1.5708,+0.0000);
        
        // // plan and execute the trajectory
        // RCLCPP_INFO(LOGGER, "Planning Joint Value Trajectory...");
        // plan_trajectory_kinematics();

        // RCLCPP_INFO(LOGGER, "Executing Joint Value Trajectory...");
        // execute_trajectory_kinematics();

        // RCLCPP_INFO(LOGGER,"Robot Drop-off Position");

        // //wait for few seconds
        // std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        // // //Attach item after grasping
        // // attach_item();

        // // //wait for few seconds
        // // std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        // //=== Release item / open the gripper ===
        // RCLCPP_INFO(LOGGER,"Opening Gripper...");

        // //setup gripper joint value
        // RCLCPP_INFO(LOGGER,"Preparing Gripper Value...");
        // setup_joint_value_gripper(+0.0000);
        
        // //plan and execute the trajectory
        // RCLCPP_INFO(LOGGER,"Planning Gripper Action...");
        // plan_trajectory_gripper();

        // RCLCPP_INFO(LOGGER,"Executing Gripper Action...");
        // detach_item(); //dynamic_degrapping
        // execute_trajectory_gripper();

        // RCLCPP_INFO(LOGGER,"Gripper Opened");

        // //wait for few seconds
        // std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        // //=== robot to 'home' position ===
        // RCLCPP_INFO(LOGGER, "Going to Home Position...");
        // RCLCPP_INFO(LOGGER, "Preparing Joint Value Trajectory...");
        // // setup_joint_value_target(+3.1416,-1.5708,+1.5708,-1.5708,-1.5708,+0.0000);
        // setup_joint_value_target(+0.0000,-1.5708,+1.5708,-1.5708,-1.5708,+0.0000);
        
        // // plan and execute the trajectory
        // RCLCPP_INFO(LOGGER, "Planning Joint Value Trajectory...");
        // plan_trajectory_kinematics();

        // RCLCPP_INFO(LOGGER, "Executing Joint Value Trajectory...");
        // execute_trajectory_kinematics();

        // RCLCPP_INFO(LOGGER,"Robot Home Position");

        //last remark
        RCLCPP_INFO(LOGGER,"Perception-Pick-n-Place Execution Complete");    
    }

private:
 // using shorthand for lengthy class references
 using MoveGroupInterface = moveit::planning_interface::MoveGroupInterface;
 using JointModelGroup = moveit::core::JointModelGroup;
 using RobotStatePtr = moveit::core::RobotStatePtr;
 using Plan = MoveGroupInterface::Plan;
 using Pose = geometry_msgs::msg::Pose;
 using RobotTrajectory = moveit_msgs::msg::RobotTrajectory;
 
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

 //declare cartesian trajectory planning variables for robot
 std::vector<Pose> cartesian_waypoints_;
 RobotTrajectory cartesian_trajectory_plan_;
 const double jump_threshold_ = 0.0;
 const double end_effector_step_ = 0.01;
 double plan_fraction_robot_ = 0.0;
 float delta_ = 0.030;

 //declare action client
 rclcpp_action::Client<FindGraspableObjects>::SharedPtr client_;

 //declare action client variables
 bool goal_done_ = false;

 //target_pose_vector
 Pose target_pose;
 int first_ = true; //counter

 //gazebo_items
 gz::transport::Node gazebo_node;
 gz::msgs::Empty gazebo_msg;
 gz::transport::Node::Publisher gazebo_left_attach_publisher; 
 gz::transport::Node::Publisher gazebo_left_detach_publisher;
 gz::transport::Node::Publisher gazebo_right_attach_publisher; 
 gz::transport::Node::Publisher gazebo_right_detach_publisher;

 //detach item
 void detach_item(){
    RCLCPP_INFO(LOGGER,"function: detach_item() activated...");

    if(gazebo_left_detach_publisher.Publish(gazebo_msg) && 
       gazebo_right_detach_publisher.Publish(gazebo_msg)){

        RCLCPP_INFO(LOGGER,"Detached item successfully!");
    }else{
        RCLCPP_INFO(LOGGER,"Failed to detached item!");
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100)); //ensure setup is good
  }


 //detach item
 void attach_item(){
    RCLCPP_INFO(LOGGER,"function: attach_item() activated...");

    if(gazebo_left_attach_publisher.Publish(gazebo_msg) &&
       gazebo_right_attach_publisher.Publish(gazebo_msg)){

        RCLCPP_INFO(LOGGER,"Attached item successfully!");
    }else{
        RCLCPP_INFO(LOGGER,"Failed to attached item!");
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100)); //ensure setup is good
  }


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

 //setup waypoints to target
 void setup_waypoints_target(float x_delta, float y_delta, float z_delta){
    //initially set target pose to current pose of robot
    target_pose_robot_ = move_group_robot_->getCurrentPose().pose;

    //add current pose to target waypoints vector
    cartesian_waypoints_.push_back(target_pose_robot_);

    //calculate desired pose from delta value for axis
    target_pose_robot_.position.x += x_delta;
    target_pose_robot_.position.y += y_delta;
    target_pose_robot_.position.z += z_delta;

    //add desired pose to target waypoints vector
    cartesian_waypoints_.push_back(target_pose_robot_);
 }

 //set joint value for gripper
 void setup_joint_value_gripper(float angle){
    joint_group_positions_gripper_[2] = angle; //robotiq_85_left_knuckle_joint
    move_group_gripper_->setJointValueTarget(joint_group_positions_gripper_);
 }

 // plan robot trajectory to target 
 void plan_trajectory_kinematics() {
    plan_success_robot_ = (move_group_robot_->plan(kinematics_trajectory_plan_) ==
                           moveit::core::MoveItErrorCode::SUCCESS);
 }

 // plan cartesian robot trajectory to target 
 void plan_trajectory_cartesian() {
    plan_fraction_robot_ = move_group_robot_->computeCartesianPath(
                            cartesian_waypoints_,
                            end_effector_step_, 
                            jump_threshold_, 
                            cartesian_trajectory_plan_);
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

 //execute cartesian planned robot trajectory
 void execute_trajectory_cartesian(){
    if(plan_fraction_robot_ >= 0.0){ //-1.0: failure | 0.0 to 1.0: success
        move_group_robot_->execute(cartesian_trajectory_plan_);
        RCLCPP_INFO(LOGGER, "Robot Cartesian Trajectory Success !");
    }else{
        RCLCPP_INFO(LOGGER, "Robot Cartesian Trajectory Failed !");
    }
 
    //clear cartesian waypoints vector
    cartesian_waypoints_.clear();
 }

 // action_server goal_response
 void goal_response_callback(std::shared_ptr<GoalHandleFind> goal_handle){
    if(!goal_handle){
        RCLCPP_ERROR(LOGGER,"Goal reject by server");
    } else{
        RCLCPP_INFO(LOGGER,"Goal accepted by server");
    }
 }

 // action_server result_callback
 void result_callback(const GoalHandleFind::WrappedResult &result){
    goal_done_ = true;
    switch(result.code){
        case rclcpp_action::ResultCode::SUCCEEDED: 
            RCLCPP_INFO(LOGGER, "Result received successfully");
            break;
        case rclcpp_action::ResultCode::ABORTED:
            RCLCPP_ERROR(LOGGER,"Goal was aborted");
            return;
        case rclcpp_action::ResultCode::CANCELED:
            RCLCPP_ERROR(LOGGER,"Goal was canceled");
            return;
        default:
            RCLCPP_ERROR(LOGGER,"Unknown result code");
            return;
    }

    // get the first object from detected list of objects
    RCLCPP_INFO(LOGGER, "# ~~~~~~~~~~~ ~~~~~~~~~~~ ~~~~~~~~~~~ #");
    RCLCPP_INFO(LOGGER, "Result: Object of Interest Position:");
    //---- multiple_obj_detection + filtering ----
    for(auto object : result.result->objects){
      if(
        // (object.object.primitives[0].type == 1) && //type=[1:BOX,2:SPHERE,3:CYLINDER,4:CONE]
        // (object.object.primitives[0].dimensions[0] < 0.06) && //width
        // (object.object.primitives[0].dimensions[1] < 0.06) && //length
        // (object.object.primitives[0].dimensions[2] < 0.12) //height
        
        (object.object.primitives[0].type == 1) && //type=[1:BOX,2:SPHERE,3:CYLINDER,4:CONE]
        (object.object.primitives[0].dimensions[0] >= 0.03) && //min_width
        (object.object.primitives[0].dimensions[0] < 0.2) && //max_width
        (object.object.primitives[0].dimensions[1] < 0.2) && //max_length
        (object.object.primitives[0].dimensions[2] < 0.2) //height 
            
        ){
          RCLCPP_INFO(LOGGER,"Type: %d",object.object.primitives[0].type);
          RCLCPP_INFO(LOGGER, "DimX: %+0.3f, DimY: %+0.3f, DimZ: %+0.3f",
              object.object.primitives[0].dimensions[0],
              object.object.primitives[0].dimensions[1],
              object.object.primitives[0].dimensions[2]);

          RCLCPP_INFO(LOGGER, "PosX: %+0.3f, PosY: %+0.3f, PosZ: %+0.3f",
              object.object.primitive_poses[0].position.x,
              object.object.primitive_poses[0].position.y,
              object.object.primitive_poses[0].position.z);
        
         if(first_){
            //assign target values           
            target_pose = object.object.primitive_poses[0];
            first_ = false;
         }

         RCLCPP_INFO(LOGGER, "TestX: %+0.3f, TestY: %+0.3f, TestZ: %+0.3f",
            target_pose.position.x,target_pose.position.y,target_pose.position.z);

          }else{
            continue;
          }
    }

    RCLCPP_INFO(LOGGER, "# ~~~~~~~~~~~ ~~~~~~~~~~~ ~~~~~~~~~~~ #");
 }

}; //class PerceptionPickNPlace

int main(int argc, char **argv){
    //start ROS coms
    rclcpp::init(argc, argv);

    //initialize node [named "perception_pick_n_place"]
    std::shared_ptr<rclcpp::Node> base_node = std::make_shared<rclcpp::Node>("perception_pick_n_place");

    //instantiate class
    PerceptionPickNPlace perception_pick_n_place_node(base_node);


    //call_action
    perception_pick_n_place_node.send_goal(); //scan_env
    while(!perception_pick_n_place_node.is_goal_done()){//get_pose
        rclcpp::spin_some(base_node);
    }
    
    //execute trajecory plan
    perception_pick_n_place_node.execute_trajectory_plan();

    //end ROS coms
    rclcpp::shutdown();

    return 0;
}
// End of Code