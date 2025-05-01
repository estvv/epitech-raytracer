/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** PluginsLoader
*/

#pragma once

// Libraries
#include <memory>
#include <iostream>
#include "Errors.hpp"

// Methods
template<class T>
std::shared_ptr<T> RayTracer::PluginsLoader::getInstance(const std::string &name)
{
    auto my_func = reinterpret_cast<std::unique_ptr<T>(*)()>(dlsym(this->_content.get(), name.c_str()));

    if (!my_func)
        throw RayTracer::Errors::PluginError(std::string(this->_filename) + ": is not a correct plugin.");
    return my_func();
}
