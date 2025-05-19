/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ModelFactory
*/

#pragma once

// Headers
#include "APluginFactory.hpp"
#include "IModels.hpp"

namespace RayTracer
{
    namespace Models
    {
        class IModels;
    };

    class ModelFactory : public APluginFactory
    {
        public:
            // Constructors
            ModelFactory(const std::string &filename);

            // Methods
            std::shared_ptr<Models::IModels> create(const std::string &path);
    };
};
