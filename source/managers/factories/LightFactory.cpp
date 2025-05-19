/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightFactory
*/

#include "LightFactory.hpp"

// Constructors
RayTracer::LightFactory::LightFactory(const std::string &filename) : APluginFactory(filename)
{
}

// Methods
std::shared_ptr<RayTracer::ILights> RayTracer::LightFactory::create(const std::string &path)
{
    std::shared_ptr<ILights>(*my_func)();

    my_func = reinterpret_cast<std::shared_ptr<ILights>(*)()>(dlsym(this->_content.get(), path.c_str()));

    if (!my_func)
        throw RayTracer::Errors::PluginError(dlerror());
    return my_func();
}
