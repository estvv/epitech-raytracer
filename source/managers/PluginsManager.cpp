/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PluginsManager
*/

// Headers
#include "PluginsManager.hpp"

// Constructors
RayTracer::PluginsManager::PluginsManager(const std::string &filename)
{
    this->_filename = filename;
    auto handle = dlopen(filename.c_str(), RTLD_LAZY);

    if (!handle)
        throw RayTracer::Errors::PluginError(dlerror());

    this->_content = std::shared_ptr<void>(handle, [](void *lambda){(void)lambda;});//dlclose(lambda);});
}

// Destructors
RayTracer::PluginsManager::~PluginsManager()
{
}
