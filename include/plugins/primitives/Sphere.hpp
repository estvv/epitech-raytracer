/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
*/

#pragma once

// Libraries
#include <cmath>
#include <vector>
#include <map>
#include <memory>
#include <functional>

// Headers
#include "Point3D.hpp"
#include "IPrimitives.hpp"
#include "Color.hpp"
#include "AttributesManager.hpp"
#include "Logger.hpp"

// Macros
#define EPSILON 1e-4

namespace RayTracer
{
    class Sphere : public virtual IPrimitives
    {
        public:
            // Constructors
            Sphere();
            Sphere(Color color, double radius, Math::Point3D center, std::string material);
            Sphere(const Sphere &sphere);
            Sphere(Sphere &&sphere);

            // Destructors
            ~Sphere();

            // Operators
            Sphere &operator=(const Sphere &sphere);
            Sphere &operator=(Sphere &&sphere);

            bool operator==(const Sphere &sphere) const;
            bool operator!=(const Sphere &sphere) const;

            // Getters
            Math::Point3D getCenter(void) const;
            double getRadius(void) const;
            Color getColor(void) const;
            std::string getMaterial(void) const;
            std::string getType(void) const;

            // Setters
            void setCenter(const Math::Point3D &center);
            void setRadius(double radius);
            void setColor(const Color &color);
            void setMaterial(const std::string &material);

            // Methods
            Math::Vector3D normalAt(const Math::Point3D &point) const;
            double getHitDistance(const RayTracer::Ray &ray) const;
            void display(void);

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);
            void rotation(void);

            private:
                Color _color;
                double _radius;
                Math::Point3D _center;
                std::string _material;
                AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const RayTracer::Sphere &sphere);
}
