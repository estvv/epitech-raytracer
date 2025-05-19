/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightFactory
*/

#pragma once

// Headers
#include "APluginFactory.hpp"
#include "ILights.hpp"

namespace RayTracer
{
    class ILights;

    class LightFactory : public APluginFactory
    {
        public:
            // Constructors
            LightFactory(const std::string &filename);

            // Methods
            std::shared_ptr<ILights> create(const std::string &path);
    };
};
