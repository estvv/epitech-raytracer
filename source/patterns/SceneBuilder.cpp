/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** SceneBuilder
*/

#include "SceneBuilder.hpp"

// Methods
RayTracer::SceneBuilder &RayTracer::SceneBuilder::addCamera(const RayTracer::Camera &camera)
{
    this->_camera = camera;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addObjects(std::vector<std::shared_ptr<RayTracer::IObjects3D>> objects)
{
    this->_objects = objects;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addLights(std::vector<std::shared_ptr<RayTracer::ILights>> lights)
{
    this->_lights = lights;
    return *this;
}

// Builder
RayTracer::Scene RayTracer::SceneBuilder::build(void)
{
    return RayTracer::Scene(this->_camera, this->_objects, this->_lights);
}
