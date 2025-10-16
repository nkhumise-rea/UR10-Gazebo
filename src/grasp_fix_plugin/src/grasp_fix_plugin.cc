#include "grasp_fix_plugin.hh"

#include <gz/plugin/Register.hh>
#include <gz/sim/System.hh>
#include <gz/sim/components/DetachableJoint.hh>
#include <gz/common/Console.hh>

#include <gz/sim/components/Name.hh>
#include <gz/sim/components/Joint.hh>
#include <gz/sim/components/JointPosition.hh>
#include <gz/sim/components/JointType.hh>
#include <gz/sim/components/Pose.hh>
#include <gz/sim/components/World.hh>
#include <gz/sim/components/ParentEntity.hh>
#include <gz/sim/components/Model.hh>
#include <gz/sim/Util.hh>
#include <gz/sim/Model.hh>
#include <gz/math/Pose3.hh>

#include <gz/sim/SdfEntityCreator.hh>

// #include <gzs/transport/Node.hh>
// #include <gzs/msgs/contacts.pb.h>
#include <sdf/Joint.hh>
#include <iterator>

// #include <map>
// #include <string>
// #include <vector>
// #include <algorithm>

using namespace grasp_fix_plugin;
using namespace gz::sim;

//Configuration of variables and subscriber
void GraspFixPlugin::Configure(const Entity &_entity,
                               const std::shared_ptr<const sdf::Element> &_sdf,
                               EntityComponentManager &_ecm,
                               EventManager &) 
{   
    //confirm_successful loading
    gz::common::Console("GraspFixPlugin Configure() called");
    // gz::log::info("GraspFixPlugin Configure() called");
    gzdbg << "[GraspFixPlugin] Configure() called!" << std::endl;

    //check model entity
    this->model_ = Model(_entity);
    this->worldEntity_ = _ecm.EntityByComponents(components::World());

    if(!this->model_.Valid(_ecm)){
        gzdbg << "[GraspFixPlugin] Invalid model entity." << std::endl;
        return;
    }

    //assign sdf_entities (links/joints) to variables
    if(_sdf->HasElement("left_finger_link")){ 
        this->leftFingerLinkName_ = _sdf->Get<std::string>("left_finger_link"); 
    }
    if(_sdf->HasElement("right_finger_link")){ 
        this->rightFingerLinkName_ = _sdf->Get<std::string>("right_finger_link"); 
    }

    if(_sdf->HasElement("gripper_joint")){ 
        this->gripperJointName_ = _sdf->Get<std::string>("gripper_joint"); 
    }
    if(_sdf->HasElement("grasp_joint_threshold")){ 
        this->jointThreshold_ = _sdf->Get<double>("grasp_joint_threshold"); 
    }

    // check whether they are all assigned
    if(this->leftFingerLinkName_.empty() || 
        this->rightFingerLinkName_.empty() || 
        this->gripperJointName_.empty()){
        gzerr << "[GraspFixPlugin] Missing gripper configuration in SDF. \n" << std::endl; 
        return;
        }      
        
    //Subscribe to physics contacts
    this->node_.Subscribe("/world/empty/pick_object/contact", //established during contact
                            &GraspFixPlugin::OnContacts, this);

    gzdbg << "[GraspFixPlugin] Plugin loaded on model [" 
                << model_.Name(_ecm) << "]" << std::endl;      
}

//Detects collisions between links
void GraspFixPlugin::OnContacts(const gz::msgs::Contacts &_msg)
//Listens to contact events
{   
    this->objectContacts_.clear(); //clear set (dictionary)
    for(int i=0; i<_msg.contact_size(); ++i){ //iterate over each contact event
        //assign variable to collision element names
        //e.g. "robot::left_finger::left_finger_collision"
        //col1 & col2 extract collision pairs
        const std::string &col1 = _msg.contact(i).collision1().name(); 
        const std::string &col2 = _msg.contact(i).collision2().name();
        
        //check if either collision belongs to left or right fingertip
        if((col1 == this->leftFingerLinkName_ || col1 == this->rightFingerLinkName_)){
            this->objectContacts_[col2].insert(col1);
        }else if((col2 == this->leftFingerLinkName_ || col2 == this->rightFingerLinkName_)){
            this->objectContacts_[col1].insert(col2);
        //e.g. objectContacts_["box::link"] = {"robot::left_finger_tip_link","robot::right_finger_tip_link"}
        }
    }
}


void GraspFixPlugin::PreUpdate(const UpdateInfo &, EntityComponentManager &_ecm)
{
    //iterate over object contacted by gripper
    for(const auto &[object, fingers] : this->objectContacts_){
        //skip if already attached
        if(this->attachedObjects_.count(object)){
            continue;
        }
        
        //require both fingers to be in contact
        if(!(fingers.count(this->leftFingerLinkName_) && 
             fingers.count(this->rightFingerLinkName_))){
            continue;
        }
            
        //Lookup gripper joint position
        auto jointEntities = entitiesFromScopedName(
            this->model_.Name(_ecm)+"::"+gripperJointName_, _ecm);
        if(jointEntities.empty()){
            gzerr << "[GraspFixPlugin] Gripper Joint not found." << std::endl;
            continue;
        }

        Entity jointEntity = *jointEntities.begin();
        auto pos = _ecm.Component<components::JointPosition>(jointEntity);
        if(!pos || pos->Data().empty()){
            gzerr << "[GraspFixPlugin] No Joint position data." << std::endl;
            continue;
        }

        if(pos->Data()[0] >= this->jointThreshold_){
            gzerr << "[GraspFixPlugin] Gripper closed." << std::endl;
            continue;
        }

        gzdbg << "[GraspFixPlugin] Grasp detected for: "<< object << std::endl;

        //Find gripper entity (use left finger)
        auto gripperLinkEntities = entitiesFromScopedName(this->leftFingerLinkName_,_ecm);
        if(gripperLinkEntities.empty()){
            gzerr << "[GraspFixPlugin] Gripper Link not found."<< std::endl;
            continue;
        }

        //Lookup object entity
        auto objectEntities = entitiesFromScopedName(object,_ecm);
        if(objectEntities.empty()){
            gzerr << "[GraspFixPlugin] Object entity not found: " 
                        << object << std::endl;
            continue;
        }

        //Create fixed joint between gripper and object
        Entity gripperEntity = *gripperLinkEntities.begin();
        Entity objectEntity = *objectEntities.begin();
        this->CreateFixedJoint(_ecm, gripperEntity, objectEntity);

        gzdbg << "[GraspFixPlugin] Attaching object: " 
                  << object << std::endl;

        //record that object is now attached to gripper
        this->attachedObjects_.insert(object);
    }
}

//Create_fixed_joint
void GraspFixPlugin::CreateFixedJoint(EntityComponentManager &_ecm, //entity_component_manager
                                      Entity _parent, //object_holder
                                      Entity _child) //object_link
{   
    //creating a joint
    static int jointID = 0; // to generate unique joint_name
    const std::string jointName = "fixed_grasp_joint_"+std::to_string(jointID++);
    auto jointToCreate = _ecm.CreateEntity(); //new joint_entity

    //Create joint called jointName
    _ecm.CreateComponent(jointToCreate, components::Joint());
    _ecm.CreateComponent(jointToCreate, components::Name(jointName));
    _ecm.CreateComponent(jointToCreate, components::JointType(sdf::JointType::FIXED));
    
    //extract child_link pose to set local joint pose
    const auto *childLinkPose = _ecm.Component<components::WorldPose>(_child);
    if(childLinkPose){
        //set joint pose to child_link location
        _ecm.CreateComponent(jointToCreate, components::Pose(childLinkPose->Data()));
        _ecm.CreateComponent(jointToCreate, components::WorldPose(childLinkPose->Data()));
    }else{
        //Or fallback to set joint pose to zero pose
        _ecm.CreateComponent(jointToCreate, components::Pose(gz::math::Pose3d::Zero)); 
        _ecm.CreateComponent(jointToCreate, components::WorldPose(gz::math::Pose3d::Zero));  
    }

    //establish joint attachment
    _ecm.CreateComponent(jointToCreate, components::DetachableJoint({_parent,_child,"fixed"})); 

    gzdbg << "[GraspFixPlugin] Object successfully attached!"<< std::endl;
}



//Register plugin
GZ_ADD_PLUGIN(
    grasp_fix_plugin::GraspFixPlugin,
    gz::sim::System,
    gz::sim::ISystemConfigure,
    gz::sim::ISystemPreUpdate
)

// gzs_ADD_PLUGIN_ALIAS(GraspFixPlugin, "grasp_fix_plugin")