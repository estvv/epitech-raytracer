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

            // virtual RayTracer::Math::Point3D getOrigin(void) const = 0;
            virtual RayTracer::Color getColor(void) const = 0;

            // Methods
            virtual void display(void) = 0;
            virtual RayTracer::Math::Vector3D calculateDirection(RayTracer::Math::Point3D hitPoint) const = 0;

            // Attributes
            virtual void initAttributes(void) = 0;
            virtual bool setAttribute(const std::string &key, Parsing::Object value) = 0;
    };
};
