/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ILights
*/

#pragma once

// Headers
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Color.hpp"
#include "Object.hpp"

namespace RayTracer
{
    class ILights
    {
        public:
            virtual ~ILights() = default;

            // Getters
            virtual Color getColor(void) const = 0;

            // Methods
            virtual void display(void) = 0;
            virtual Math::Vector3D calculateDirection(Math::Point3D hitPoint) const = 0;
            virtual double getDistance(RayTracer::Math::Point3D hitPoint) const = 0;

            // Attributes
            virtual void initAttributes(void) = 0;
            virtual bool setAttribute(const std::string &key, Parsing::Object value) = 0;
            virtual bool hasPosition() const = 0;
    };
};
