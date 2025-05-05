/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Ray
*/

#pragma once

// Libraries
#include <iostream>

// Headers
#include "Point3D.hpp"
#include "Logger.hpp"

namespace RayTracer
{
    class Ray
    {
        public:
            // Constructors
            Ray();
            Ray(Math::Point3D origin, Math::Vector3D direction);
            Ray(const Ray &ray);
            Ray(Ray &&ray);

            // Operators
            Ray &operator=(const Ray &vector);
            Ray &operator=(Ray &&vector);

            bool operator==(const Ray &vector) const;
            bool operator!=(const Ray &vector) const;

            // Destructors
            ~Ray();

            // Getters
            Math::Point3D getOrigin(void) const;
            Math::Vector3D getDirection(void) const;

            // Setters
            void setOrigin(const Math::Point3D &origin);
            void setDirection(const Math::Vector3D &direction);

        private:
            Math::Point3D _origin;
            Math::Vector3D _direction;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Ray &ray);
};
