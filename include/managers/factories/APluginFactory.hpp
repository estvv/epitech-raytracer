/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** APluginFactory
*/

#pragma once

// Libraries
#include <memory>
#include <dlfcn.h>
#include <iostream>

// Headers
#include "IPluginFactory.hpp"
#include "Errors.hpp"

namespace RayTracer
{
    class APluginFactory : public virtual IPluginFactory
    {
        public:
            APluginFactory(const std::string &filename);

        protected:
            std::string _filename;
            std::shared_ptr<void> _content;
    };
};
