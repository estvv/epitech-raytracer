/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** MaterialBuilder
*/

#include "MaterialBuilder.hpp"

// Methods
RayTracer::MaterialBuilder &RayTracer::MaterialBuilder::addModels(std::vector<std::shared_ptr<RayTracer::Models::Model>> models)
{
    this->_models = models;
    return *this;
}

RayTracer::MaterialBuilder &RayTracer::MaterialBuilder::addReflection(double reflectivity, double fuzz)
{
    this->_reflectivity = reflectivity;
    this->_fuzz = fuzz;
    return *this;
}

RayTracer::MaterialBuilder &RayTracer::MaterialBuilder::addRefraction(double refractivity, double ior)
{
    this->_refractivity = refractivity;
    this->_ior = ior;
    return *this;
}

RayTracer::MaterialBuilder &RayTracer::MaterialBuilder::addTransparency(double transparency)
{
    this->_transparency = transparency;
    return *this;
}

// Builder
std::shared_ptr<RayTracer::Material> RayTracer::MaterialBuilder::build(void)
{
    return std::make_shared<Material>(this->_models, this->_reflectivity, this->_fuzz, this->_refractivity, this->_ior, this->_transparency);
}
