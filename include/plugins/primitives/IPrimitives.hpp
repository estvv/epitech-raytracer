/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IPrimitives
*/

#pragma once

// Libraries
#include "Ray.hpp"
#include "Color.hpp"
#include "Object.hpp"
#include "RotationMatrix.hpp"

namespace RayTracer
{
    namespace Parsing
    {
        class Object;
    };

    class IPrimitives
    {
        public:
            // Destructors
            virtual ~IPrimitives() = default;

            // Getters
            virtual Color getColor(void) const = 0;
            virtual std::string getType(void) const = 0;
            virtual std::string getMaterial(void) const = 0;
            virtual std::string getTexture(void) const = 0;

            // Setters
            virtual void setScale(double scale) = 0;

            // Methods
            virtual void scaling(void) = 0;
            virtual Math::Vector3D normalAt(const Math::Point3D &point) const = 0;
            virtual double getHitDistance(const Ray &ray) const = 0;
            virtual std::pair<double, double> getUV(Math::Point3D &point) const = 0;
            virtual void display(void) = 0;

            // Attributes
            virtual void initAttributes(void) = 0;
            virtual bool setAttribute(const std::string &key, Parsing::Object value) = 0;
    };
};
