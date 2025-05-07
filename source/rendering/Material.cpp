/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Material
*/

// Headers
#include "Material.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const Material &material)
{
    return os << "(Material: (Reflectivity: " << material.getReflectivity() << "), (Fuzz: " << material.getFuzz() << "), (Refractivity: " << material.getRefractivity() << "), (IOR: " << material.getIOR() << "), (Roughness: " << material.getRoughness() << "))";
}

// Constructors
RayTracer::Material::Material()
{
    this->_reflectivity = 0;
    this->_fuzz = 0;
    this->_refractivity = 0;
    this->_ior = 0;
    this->_roughness = 0;
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Material::Material(const std::vector<std::shared_ptr<Models::Model>> &models, double reflectivity, double fuzz, double refractivity, double ior, double roughness)
{
    this->_models = models;
    this->_reflectivity = reflectivity;
    this->_fuzz = fuzz;
    this->_refractivity = refractivity;
    this->_ior = ior;
    this->_roughness = roughness;
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

// Destructors
RayTracer::Material::~Material()
{
}

// Getters
std::vector<std::shared_ptr<RayTracer::Models::Model>> RayTracer::Material::getModels(void) const
{
    return this->_models;
}

double RayTracer::Material::getReflectivity(void) const
{
    return this->_reflectivity;
}

double RayTracer::Material::getFuzz(void) const
{
    return this->_fuzz;
}

double RayTracer::Material::getRefractivity(void) const
{
    return this->_refractivity;
}

double RayTracer::Material::getIOR(void) const
{
    return this->_ior;
}

double RayTracer::Material::getRoughness(void) const
{
    return this->_roughness;
}

// Methods
RayTracer::Color RayTracer::Material::shade(const ModelInfos &infos) const
{
    Color result = infos.getBaseColor();

    if (this->_models.empty())
        return result;

    result *= infos.getAmbient();

    for (auto &model : this->_models) {
        result += model->getModel()->compute(infos);
    }
    return result;
}

void RayTracer::Material::display(void) const
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}
