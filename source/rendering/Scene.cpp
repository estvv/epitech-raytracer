/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

// Headers
#include "Scene.hpp"

// Constructors
RayTracer::Scene::Scene(std::shared_ptr<Camera> camera, std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::IPrimitives>>> objects, std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> lights, double ambient, double diffuse)
{
    this->_camera = camera;
    this->_objects = objects;
    this->_lights = lights;
    this->_ambient = ambient;
    this->_diffuse = diffuse;
}

RayTracer::Scene::Scene(const Scene &scene)
{
    this->_camera = scene._camera;
}

RayTracer::Scene::Scene(Scene &&scene)
{
    this->_camera = scene._camera;
}

// Destructors
RayTracer::Scene::~Scene()
{
}

// Operators
RayTracer::Scene &RayTracer::Scene::operator=(const RayTracer::Scene &scene)
{
    this->_camera = scene._camera;
    return *this;
}

RayTracer::Scene &RayTracer::Scene::operator=(RayTracer::Scene &&scene)
{
    this->_camera = scene._camera;
    return *this;
}

// Getters
std::shared_ptr<RayTracer::Camera> RayTracer::Scene::getCamera(void) const
{
    return this->_camera;
}

std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::IPrimitives>>> RayTracer::Scene::getObjects(void) const
{
    return this->_objects;
}

std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> RayTracer::Scene::getLights(void) const
{
    return this->_lights;
}

double RayTracer::Scene::getAmbient(void) const
{
    return this->_ambient;
}

double RayTracer::Scene::getDiffuse(void) const
{
    return this->_diffuse;
}
