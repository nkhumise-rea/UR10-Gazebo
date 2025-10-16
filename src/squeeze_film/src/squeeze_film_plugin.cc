#include "squeeze_film_plugin.hh"
#include <gz/plugin/Register.hh>


#include <gz/sim/System.hh>
#include <gz/sim/Entity.hh>
#include <gz/sim/Util.hh>
#include <gz/sim/Model.hh>

#include <gz/math/Pose3.hh>
#include <gz/math/Vector3.hh>
#include <gz/math/Helpers.hh>

#include <gz/sim/components/Visual.hh>
#include <gz/sim/components/Collision.hh>
#include <gz/sim/components/Pose.hh>
#include <gz/sim/components/Name.hh>
#include <gz/sim/components/World.hh>
#include <gz/sim/components/Geometry.hh>

#include <gz/sim/components/Component.hh>
#include <gz/sim/EntityComponentManager.hh>


//Register_plugin
GZ_ADD_PLUGIN(
    squeeze_film::SqueezeFilm,
    gz::sim::System,
    squeeze_film::SqueezeFilm::ISystemConfigure,
    squeeze_film::SqueezeFilm::ISystemPreUpdate,
    squeeze_film::SqueezeFilm::ISystemUpdate,
    squeeze_film::SqueezeFilm::ISystemPostUpdate,
    squeeze_film::SqueezeFilm::ISystemReset)

using namespace squeeze_film;

SqueezeFilm::SqueezeFilm() //constructor
{

}

SqueezeFilm::~SqueezeFilm() //deconstructor
{

}

//executed once after loading plugin
void SqueezeFilm::Configure(const gz::sim::Entity &_entity,
                            const std::shared_ptr<const sdf::Element> &_sdf,
                            gz::sim::EntityComponentManager &_ecm,
                            gz::sim::EventManager &_eventMgr)
{
    // gzmsg << "SqueezeFilm::Configure" << std::endl;
    std::cout << "[SqueezeFilmPlugin] SqueezeFilm::Configure" << std::endl;

    //check model entity
    this->modelEntity_ = _entity;
    // gzerr << "[SqueezeFilmPlugin] Configure on entity: " << _entity << std::endl;
    std::cout << "[SqueezeFilmPlugin] Configure on entity: " << _entity << std::endl;

    ///###### updateblobvisual ######////

    //assign model entity
    auto model = gz::sim::Model(this->modelEntity_);
    if(!model.Valid(_ecm)){
        gzerr << "[SqueezeFilmPlugin] Invalid model entity." << std::endl;
        return;
    }else{
        std::cout << "[SqueezeFilmPlugin] Valid model entity!" << std::endl;
    }

    //assing link_by_name
    auto link = model.LinkByName(_ecm, "glue_blob_link1");
    if(!link){
        gzerr << "[SqueezeFilmPlugin] Invalid link entity!" << std::endl;
        return;
    } else{
        std::cout << "[SqueezeFilmPlugin] Valid link entity!" << std::endl;
    }

    //acquire set_of_entities
    auto SetofVisualEntities = gz::sim::entitiesFromScopedName(
                            model.Name(_ecm)+"::glue_blob_link1::glue_blob_visual",
                            _ecm);
    if(SetofVisualEntities.empty()){
        gzerr << "[SqueezeFilmPlugin] No Set of visual entities!" << std::endl;
        return;
    } else{
        std::cout << "[SqueezeFilmPlugin] Valid Set of visual entities!" << std::endl;
    }

    //assign visual_entity from set
    gz::sim::Entity visualEntity = *SetofVisualEntities.begin();
    if (!visualEntity){
        gzerr << "[SqueezeFilmPlugin] Entity has no visual: " << std::endl;
        return;
    } else{
        std::cout << "[SqueezeFilmPlugin] Valid visual entity!" << std::endl;
    }

    // Get geometry_component
    auto geometryComponent = _ecm.Component<gz::sim::components::Geometry>(visualEntity);
    if (!geometryComponent){
        gzerr << "[SqueezeFilmPlugin] No geometry found on visual: " << std::endl;
        return;
    } else{
        std::cout << "[SqueezeFilmPlugin] Valid geometry component!" << std::endl;
    }

    //Get cylinder_component
    auto cylinderComponent = _ecm.Component<gz::sim::components::Geometry>(visualEntity);


    
    // gz::math::Vector3d newScale(2*radius,2*radius,h); //vector variable: newScale with (values)
    // gz::math::Vector3d newScale(1.2,1.2,0.3); //vector variable: newScale with (values)
    // auto visualCompPtr = _ecm.Component<gz::sim::components::Visual>(*visualEntity.begin());
    // std::cout << "[SqueezeFilmPlugin] Valid VisualCompPtr!" << std::endl;

    // if(visualCompPtr){
    //     visualCompPtr->SetLocalScale(newScale);
    // }





}

//specifies what occurs at time dt
void SqueezeFilm::PreUpdate(const gz::sim::UpdateInfo &_info, 
                            gz::sim::EntityComponentManager &_ecm)
{
    // gzmsg << "SqueezeFilm::PreUpdate" << std::endl;
    std::cout << "[SqueezeFilmPlugin] SqueezeFilm::PreUpdate" << std::endl;

    // //1. read contact force using ContactSensor
    // double f = ReadForceFromContactSensor(_ecm);

    // //2. evolve system over dt
    // double dt = _info.dt.count(); //seconds
    // this->t += dt; //time

    // this->h = ComputeHeight(); //height
    // this->dh = ComputeHeightRate(); //height_rate
    // this->u = ComputeVelocity(); //velocity
    // this->A = ComputeArea(); //area
    // this->dP = ComputePressureDifference(); //pressure_difference
    // this->Fr = ComputeReactiveForce(); //reactive_force

    // //3. update visual scale and collision geometry
    // UpdateBlobVisualGeometry(_ecm, this->h, this->r);

    // //4. apply reaction force
    // ApplyReactionForce(_ecm, this->Fr);
}

//simulates what happens at time dt
void SqueezeFilm::Update(const gz::sim::UpdateInfo &_info, 
                         gz::sim::EntityComponentManager &_ecm)
{
    gzmsg << "SqueezeFilm::Update" << std::endl;
}

//reads out results at end of simulation step
void SqueezeFilm::PostUpdate(const gz::sim::UpdateInfo &_info, 
                             const gz::sim::EntityComponentManager &_ecm)
{
    gzmsg << "SqueezeFilm::PostUpdate" << std::endl;
}

//executed once after resetting plugin
void SqueezeFilm::Reset(const gz::sim::UpdateInfo &_info, 
                        gz::sim::EntityComponentManager &_ecm)
{
    gzmsg << "SqueezeFilm::Reset" << std::endl;
}