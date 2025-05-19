/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

// Headers
#include "Scene.hpp"

// Constructors
RayTracer::Scene::Scene(std::shared_ptr<Camera> camera, std::vector<std::shared_ptr<Primitive>> primitives, std::vector<std::shared_ptr<Light>> lights, std::map<std::string, std::shared_ptr<Material>> materials, std::map<std::string, std::shared_ptr<Texture>> textures, double ambient, double depth, const Color &backgroundColor, double antialiasingN, double ambientOcclusion, double colorBleedStrength, double shadingDetail)
{
    this->_camera = camera;
    this->_primitives = primitives;
    this->_lights = lights;
    this->_materials = materials;
    this->_textures = textures;
    this->_ambient = ambient;
    this->_depth = depth;
    this->_backgroundColor = backgroundColor;
    this->_antialiasingN = antialiasingN;
    this->_ambientOcclusion = ambientOcclusion;
    this->_colorBleedStrength = colorBleedStrength;
    this->_shadingDetail = shadingDetail;

}

RayTracer::Scene::Scene(const Scene &scene)
{
    this->_camera = scene._camera;
    this->_primitives = scene._primitives;
    this->_lights = scene._lights;
    this->_materials = scene._materials;
    this->_textures = scene._textures;
    this->_ambient = scene._ambient;
    this->_depth = scene._depth;
    this->_backgroundColor = scene._backgroundColor;
    this->_antialiasingN = scene._antialiasingN;
    this->_ambientOcclusion = scene._ambientOcclusion;
    this->_colorBleedStrength = scene._colorBleedStrength;
    this->_shadingDetail = scene._shadingDetail;
}

RayTracer::Scene::Scene(Scene &&scene)
{
    this->_camera = scene._camera;
    this->_primitives = scene._primitives;
    this->_lights = scene._lights;
    this->_materials = scene._materials;
    this->_textures = scene._textures;
    this->_ambient = scene._ambient;
    this->_depth = scene._depth;
    this->_backgroundColor = scene._backgroundColor;
    this->_antialiasingN = scene._antialiasingN;
    this->_ambientOcclusion = scene._ambientOcclusion;
    this->_colorBleedStrength = scene._colorBleedStrength;
    this->_shadingDetail = scene._shadingDetail;
}

// Destructors
RayTracer::Scene::~Scene()
{
}

// Operators
RayTracer::Scene &RayTracer::Scene::operator=(const RayTracer::Scene &scene)
{
    this->_camera = scene._camera;
    this->_primitives = scene._primitives;
    this->_lights = scene._lights;
    this->_materials = scene._materials;
    this->_textures = scene._textures;
    this->_ambient = scene._ambient;
    this->_depth = scene._depth;
    this->_backgroundColor = scene._backgroundColor;
    this->_antialiasingN = scene._antialiasingN;
    this->_ambientOcclusion = scene._ambientOcclusion;
    this->_colorBleedStrength = scene._colorBleedStrength;
    this->_shadingDetail = scene._shadingDetail;
    return *this;
}

RayTracer::Scene &RayTracer::Scene::operator=(RayTracer::Scene &&scene)
{
    this->_camera = scene._camera;
    this->_primitives = scene._primitives;
    this->_lights = scene._lights;
    this->_materials = scene._materials;
    this->_textures = scene._textures;
    this->_ambient = scene._ambient;
    this->_depth = scene._depth;
    this->_backgroundColor = scene._backgroundColor;
    this->_antialiasingN = scene._antialiasingN;
    this->_ambientOcclusion = scene._ambientOcclusion;
    this->_colorBleedStrength = scene._colorBleedStrength;
    this->_shadingDetail = scene._shadingDetail;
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

const std::map<std::string, std::shared_ptr<RayTracer::Texture>> &RayTracer::Scene::getTextures(void) const
{
    return this->_textures;
}

double RayTracer::Scene::getAmbient(void) const
{
    return this->_ambient;
}

double RayTracer::Scene::getDepth(void) const
{
    return this->_depth;
}

const RayTracer::Color &RayTracer::Scene::getBackgroundColor(void) const
{
    return this->_backgroundColor;
}

double RayTracer::Scene::getAntialiasingN(void) const
{
    return this->_antialiasingN;
}

double RayTracer::Scene::getAmbientOcclusion(void) const
{
    return this->_ambientOcclusion;
}

double RayTracer::Scene::getColorBleedStrength(void) const
{
    return this->_colorBleedStrength;
}

double RayTracer::Scene::getShadingDetail(void) const
{
    return this->_shadingDetail;
}
