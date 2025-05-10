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

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addPrimitives(std::vector<std::shared_ptr<Primitive>> primitives)
{
    this->_primitives = primitives;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addLights(std::vector<std::shared_ptr<Light>> lights)
{
    this->_lights = lights;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addMaterials(std::map<std::string, std::shared_ptr<Material>> material)
{
    this->_materials = material;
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

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addBackgroundColor(const Color &backgroundColor)
{
    this->_backgroundColor = backgroundColor;
    return *this;
}

// Builder
std::shared_ptr<RayTracer::Scene> RayTracer::SceneBuilder::build(void)
{
    return std::make_shared<RayTracer::Scene>(this->_camera, this->_primitives, this->_lights, this->_materials, this->_ambient, this->_diffuse, this->_backgroundColor);
}
