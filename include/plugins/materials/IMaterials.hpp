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

            // Getters
            virtual double getReflectivity(void) const = 0;
            virtual double getRefractivity(void) const = 0;
            virtual double getFuzz(void) const = 0;

            // Methods
            virtual void display(void) = 0;

            // Attributes
            virtual void initAttributes(void) = 0;
            virtual bool setAttribute(const std::string &key, Parsing::Object value) = 0;
    };
};
