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

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addTextures(std::map<std::string, std::shared_ptr<Texture>> texture)
{
    this->_textures = texture;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addAmbient(double ambient)
{
    this->_ambient = ambient;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addDepth(double depth)
{
    this->_depth = depth;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addBackgroundColor(const Color &backgroundColor)
{
    this->_backgroundColor = backgroundColor;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addAntialiasingN(double antialiasingN)
{
    this->_antialiasingN = antialiasingN;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addAmbientOcclusion(double ambientOcclusion)
{
    this->_ambientOcclusion = ambientOcclusion;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addColorBleedStrength(double colorBleedStrength)
{
    this->_colorBleedStrength = colorBleedStrength;
    return *this;
}

RayTracer::SceneBuilder &RayTracer::SceneBuilder::addShadingDetail(double shadingDetail)
{
    this->_shadingDetail = shadingDetail;
    return *this;
}

// Builder
std::shared_ptr<RayTracer::Scene> RayTracer::SceneBuilder::build(void)
{
    return std::make_shared<RayTracer::Scene>(this->_camera, this->_primitives, this->_lights, this->_materials, this->_textures, this->_ambient, this->_depth, this->_backgroundColor, this->_antialiasingN, this->_ambientOcclusion, this->_colorBleedStrength, this->_shadingDetail);
}
