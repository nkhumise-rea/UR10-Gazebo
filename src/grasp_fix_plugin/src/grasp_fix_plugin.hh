#ifndef GRASP_FIX_PLUGIN_HH
#define GRASP_FIX_PLUGIN_HH

#include <gz/sim/System.hh>
#include <gz/sim/EntityComponentManager.hh>
#include <gz/sim/Model.hh>

#include <gz/transport/Node.hh>
#include <gz/msgs/contacts.pb.h>

#include <map>
#include <set>
#include <string>

namespace grasp_fix_plugin
{
    class GraspFixPlugin : public gz::sim::System,
                           public gz::sim::ISystemConfigure,
                           public gz::sim::ISystemPreUpdate
    {   
        //Configure variables & subscribe_to_physics-contacts_topic
        public: void Configure(const gz::sim::Entity &_entity,
                               const std::shared_ptr<const sdf::Element> &_sdf,
                               gz::sim::EntityComponentManager &_ecm,
                               gz::sim::EventManager &_eventMgr) override;       
        
        //Due-diligence before creating_fixed_joint
        public: void PreUpdate(const gz::sim::UpdateInfo &_info, 
                               gz::sim::EntityComponentManager &_ecm) override;

        //Callback when contact messages are received
        private: void OnContacts(const gz::msgs::Contacts &msg);

        //Create fixed_joint between gripper_n_object
        private: void CreateFixedJoint(gz::sim::EntityComponentManager &_ecm, //entity_component_manager
                                       gz::sim::Entity _parent, //object_holder
                                       gz::sim::Entity _child); //object_link
        
        //Gazebo model and world entities
        private: gz::sim::Model model_{gz::sim::kNullEntity};
        private: gz::sim::Entity worldEntity_{gz::sim::kNullEntity};
        private: gz::sim::Entity activateGraspJointEntity_{gz::sim::kNullEntity};
  
        //Configurable names loaded from SDF
        private: std::string leftFingerLinkName_; //parent_name
        private: std::string rightFingerLinkName_;
        private: std::string gripperJointName_;
        private: double jointThreshold_;

        //Map object namnes to set of finger links currently in contact
        private: std::map<std::string, std::set<std::string>> objectContacts_;

        //Set of object names that are already attached
        private: std::set<std::string> attachedObjects_;

        //Gazebo Transport node for contact subscription
        private: gz::transport::Node node_;

    };    
} 

#endif //GRASP_FIX_PLUGIN_HH

