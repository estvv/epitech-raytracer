/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IMaterial
*/

#pragma once

// Headers
#include "Point3D.hpp"
#include "Color.hpp"
#include "Object.hpp"

namespace RayTracer
{
    class IMaterials
    {
        public:
            virtual ~IMaterials() = default;

            // Attributes
            virtual void initAttributes(void) = 0;
            virtual bool setAttribute(const std::string &key, Parsing::Object value) = 0;
    };
};
