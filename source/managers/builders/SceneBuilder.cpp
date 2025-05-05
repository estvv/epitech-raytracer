/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** SceneBuilder
*/

#include "SceneBuilder.hpp"

// Methods
RayTracer::SceneBuilder &RayTracer::SceneBuilder::addCamera(const std::shared_ptr<Camera> &camera)
{
    this->_camera = camera;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addObjects(std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::IPrimitives>>> objects)
{
    this->_objects = objects;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addLights(std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> lights)
{
    this->_lights = lights;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addAmbient(double ambient)
{
    this->_ambient = ambient;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addDiffuse(double diffuse)
{
    this->_diffuse = diffuse;
    return *this;
}

// Builder
std::shared_ptr<RayTracer::Scene> RayTracer::SceneBuilder::build(void)
{
    return std::make_shared<RayTracer::Scene>(this->_camera, this->_objects, this->_lights, this->_ambient, this->_diffuse);
}
