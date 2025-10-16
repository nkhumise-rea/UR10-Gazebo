#ifndef SYSTEM_PLUGIN_SQUEEZE_FILM_HH
#define SYSTEM_PLUGIN_SQUEEZE_FILM_HH

#include <gz/sim/System.hh>
#include <gz/sim/EntityComponentManager.hh>
#include <gz/sim/Model.hh>

namespace squeeze_film
{
    class SqueezeFilm: public gz::sim::System,
                       public gz::sim::ISystemConfigure,
                       public gz::sim::ISystemPreUpdate,
                       public gz::sim::ISystemUpdate,
                       public gz::sim::ISystemPostUpdate,
                       public gz::sim::ISystemReset
    {
        public: SqueezeFilm(); //constructor

        public: ~SqueezeFilm() override; //deconstructor

        //executed once after loading plugin
        public: void Configure(const gz::sim::Entity &_entity,
                               const std::shared_ptr<const sdf::Element> &_sdf,
                               gz::sim::EntityComponentManager &_ecm,
                               gz::sim::EventManager &_eventMgr) override;
        
        //specifies what occurs at time dt
        public: void PreUpdate(const gz::sim::UpdateInfo &_info, 
                               gz::sim::EntityComponentManager &_ecm) override;
        
        //simulates what happens at time dt
        public: void Update(const gz::sim::UpdateInfo &_info, 
                            gz::sim::EntityComponentManager &_ecm) override;

        //reads out results at end of simulation step
        public: void PostUpdate(const gz::sim::UpdateInfo &_info, 
                                const gz::sim::EntityComponentManager &_ecm) override;

        //executed once after resetting plugin
        public: void Reset(const gz::sim::UpdateInfo &_info, 
                           gz::sim::EntityComponentManager &_ecm) override;
    
        //Gazebo entities
        private: gz::sim::Entity modelEntity_{gz::sim::kNullEntity};
    
    
    
    };
}

#endif //SYSTEM_PLUGIN_SQUEEZE_FILM_HH