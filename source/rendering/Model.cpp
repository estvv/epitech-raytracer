/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Model
*/

// Headers
#include "Model.hpp"

// Constructors
RayTracer::Models::Model::Model(const std::shared_ptr<PluginsManager> &loader, const std::shared_ptr<IModels> &model)
{
    this->_loader = loader;
    this->_model = model;
}

// Destructors
RayTracer::Models::Model::~Model()
{
}

// Operators
RayTracer::Models::Model::operator bool(void) const
{
    return static_cast<bool>(this->_model);
}

// Getters
std::shared_ptr<RayTracer::Models::IModels> RayTracer::Models::Model::getModel(void) const
{
    return this->_model;
}

std::shared_ptr<RayTracer::PluginsManager> RayTracer::Models::Model::getLoader(void) const
{
    return this->_loader;
}
