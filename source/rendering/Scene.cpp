/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

// Headers
#include "Scene.hpp"

// Constructors
RayTracer::Scene::Scene(std::shared_ptr<Camera> camera, std::vector<std::shared_ptr<Primitive>> primitives, std::vector<std::shared_ptr<Light>> lights, std::map<std::string, std::shared_ptr<Material>> materials, double ambient, double diffuse, const Color &backgroundColor)
{
    this->_camera = camera;
    this->_primitives = primitives;
    this->_lights = lights;
    this->_materials = materials;
    this->_ambient = ambient;
    this->_diffuse = diffuse;
    this->_backgroundColor = backgroundColor;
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

const std::vector<std::shared_ptr<RayTracer::Primitive>> &RayTracer::Scene::getPrimitives(void) const
{
    return this->_primitives;
}

const std::vector<std::shared_ptr<RayTracer::Light>> &RayTracer::Scene::getLights(void) const
{
    return this->_lights;
}

const std::map<std::string, std::shared_ptr<RayTracer::Material>> &RayTracer::Scene::getMaterials(void) const
{
    return this->_materials;
}

double RayTracer::Scene::getAmbient(void) const
{
    return this->_ambient;
}

double RayTracer::Scene::getDiffuse(void) const
{
    return this->_diffuse;
}

const RayTracer::Color &RayTracer::Scene::getBackgroundColor(void) const
{
    return this->_backgroundColor;
}
