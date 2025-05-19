/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PrimitiveFactory
*/

#include "PrimitiveFactory.hpp"

// Constructors
RayTracer::PrimitiveFactory::PrimitiveFactory(const std::string &filename) : APluginFactory(filename)
{
}

// Methods
std::shared_ptr<RayTracer::IPrimitives> RayTracer::PrimitiveFactory::create(const std::string &path)
{
    std::shared_ptr<IPrimitives>(*my_func)();

    my_func = reinterpret_cast<std::shared_ptr<IPrimitives>(*)()>(dlsym(this->_content.get(), path.c_str()));

    if (!my_func)
        throw RayTracer::Errors::PluginError(dlerror());
    return my_func();
}
