/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PluginsLoader
*/

#pragma once

// Libraries
#include <memory>
#include <dlfcn.h>
#include <iostream>

// Headers
#include "Errors.hpp"

namespace RayTracer
{
    class PluginsLoader
    {
        public:
            // Constructors
            PluginsLoader(const std::string &filename);

            // Destructors
            ~PluginsLoader();

            // Methods
            template<class T>
            std::shared_ptr<T> getInstance(const std::string &name);

        private:
            std::shared_ptr<void> _content;
            std::string _filename;
    };
};

// Templates
#include "PluginsLoader.tpp"
