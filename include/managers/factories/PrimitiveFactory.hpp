/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PrimitiveFactory
*/

#pragma once

// Headers
#include "APluginFactory.hpp"
#include "IPrimitives.hpp"

namespace RayTracer
{
    class IPrimitives;

    class PrimitiveFactory : public APluginFactory
    {
        public:
            // Constructors
            PrimitiveFactory(const std::string &filename);

            // Methods
            std::shared_ptr<IPrimitives> create(const std::string &path);
    };
};
