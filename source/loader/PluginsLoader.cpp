/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PluginsLoader
*/

#include "PluginsLoader.hpp"

// Constructors
RayTracer::PluginsLoader::PluginsLoader(const std::string &filename)
{
    auto handle = dlopen(filename.c_str(), RTLD_LAZY);

    if (!handle)
        throw RayTracer::Errors::PluginError(dlerror());

    this->_content = std::shared_ptr<void>(handle, [](void *lambda){dlclose(lambda);});
}

// Destructors
RayTracer::PluginsLoader::~PluginsLoader()
{
}
