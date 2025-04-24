/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

#include "Scene.hpp"
#include "ILights.hpp"

// Constructors
RayTracer::Scene::Scene(Camera camera,  std::vector<std::shared_ptr<RayTracer::IObjects3D>> objects, std::vector<std::shared_ptr<RayTracer::ILights>> lights)
{
    this->_camera = camera;
    this->_objects = objects;
    this->_lights = lights;
}

RayTracer::Scene::Scene(const Scene &other)
{
    this->_camera = other._camera;
}

// Destructors
RayTracer::Scene::~Scene()
{
}

// Operators
RayTracer::Scene &RayTracer::Scene::operator=(const RayTracer::Scene &other)
{
    this->_camera = other._camera;
    return *this;
}

// Getters
RayTracer::Camera RayTracer::Scene::getCamera(void)
{
    return this->_camera;
}

std::vector<std::shared_ptr<RayTracer::IObjects3D>> RayTracer::Scene::getObjects(void)
{
    return this->_objects;
}

std::vector<std::shared_ptr<RayTracer::ILights>> RayTracer::Scene::getLights(void)
{
    return this->_lights;
}
