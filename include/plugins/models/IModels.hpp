/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IModels
*/

#pragma once

// Headers
#include "Object.hpp"
#include "ModelInfos.hpp"

namespace RayTracer
{
    namespace Models
    {
        class IModels
        {
            public:
                // Destructors
                virtual ~IModels() = default;

                // Getters
                virtual std::string getType(void) const = 0;

                // Methods
                virtual Color compute(const ModelInfos &infos) const = 0;
                virtual void display(void) const = 0;

                // Attributes
                virtual void initAttributes(void) = 0;
                virtual bool setAttribute(const std::string &key, Parsing::Object value) = 0;
        };
    };
};
