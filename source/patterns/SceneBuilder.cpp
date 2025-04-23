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

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addPrimitive(std::shared_ptr<RayTracer::IObjects3D> primitive)
{
    this->_Objects3D.push_back(primitive);
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addObjects3D(std::vector<std::shared_ptr<RayTracer::IObjects3D>> Objects3D)
{
    this->_Objects3D = Objects3D;
    return *this;
}

// Builder
RayTracer::Scene RayTracer::SceneBuilder::build(void)
{
    return RayTracer::Scene(this->_camera, this->_Objects3D);
}
