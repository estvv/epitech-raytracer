/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** PluginsManager
*/

#pragma once

// Libraries
#include <memory>
#include <iostream>

// Headers
#include "Errors.hpp"

// Methods
template<class T>
std::shared_ptr<T> RayTracer::PluginsManager::getInstance(const std::string &name)
{
    std::shared_ptr<T>(*my_func)();

    my_func = reinterpret_cast<std::shared_ptr<T>(*)()>(dlsym(this->_content.get(), name.c_str()));

    if (!my_func)
        throw RayTracer::Errors::PluginError(dlerror());
    return my_func();
}
