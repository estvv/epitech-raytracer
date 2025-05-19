/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** APluginFactory
*/

// Headers
#include "APluginFactory.hpp"

// Constructors
RayTracer::APluginFactory::APluginFactory(const std::string &filename)
{
    this->_filename = filename;
    auto handle = dlopen(filename.c_str(), RTLD_LAZY);

    if (!handle)
        throw RayTracer::Errors::PluginError(dlerror());

    this->_content = std::shared_ptr<void>(handle, [](void *lambda){dlclose(lambda);});
}
