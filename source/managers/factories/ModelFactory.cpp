/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ModelFactory
*/

#include "ModelFactory.hpp"

// Constructors
RayTracer::ModelFactory::ModelFactory(const std::string &filename) : APluginFactory(filename)
{
}

// Methods
std::shared_ptr<RayTracer::Models::IModels> RayTracer::ModelFactory::create(const std::string &path)
{
    std::shared_ptr<Models::IModels>(*my_func)();

    my_func = reinterpret_cast<std::shared_ptr<Models::IModels>(*)()>(dlsym(this->_content.get(), path.c_str()));

    if (!my_func)
        throw RayTracer::Errors::PluginError(dlerror());
    return my_func();
}
