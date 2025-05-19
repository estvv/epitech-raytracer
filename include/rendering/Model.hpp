/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Model
*/

#pragma once

// Headers
#include "IModels.hpp"
#include "ModelFactory.hpp"

namespace RayTracer
{
    namespace Models
    {
        class Model
        {
            public:
                // Constructors
                Model(const std::shared_ptr<ModelFactory> &loader, const std::shared_ptr<IModels> &model);

                // Destructors
                ~Model();

                // Operators
                operator bool(void) const;

                // Getters
                std::shared_ptr<IModels> getModel(void) const;
                std::shared_ptr<ModelFactory> getLoader(void) const;

            private:
                std::shared_ptr<ModelFactory> _loader;
                std::shared_ptr<IModels> _model;
        };
    };
};
