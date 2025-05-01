/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Plane.hpp
*/

#pragma once

// Libraries
#include <cmath>

// Headers
#include "Point3D.hpp"
#include "IPrimitives.hpp"
#include "Axis.hpp"
#include "Color.hpp"

namespace RayTracer
{
    class Plane : public virtual IPrimitives
    {
        public:
            // Constructors
            Plane();
            Plane(Color color, Math::Axis axis, Math::Point3D angle, double position);

            // Destructors
            ~Plane();

            // Getters
            Color getColor(void) const;
            Math::Point3D angle(void) const;
            Math::Axis axis(void) const;
            double position(void) const;

            // Methods
            Math::Vector3D normalAt(const Math::Point3D &point) const;
            double getHitDistance(const RayTracer::Ray &ray) const;

        private:
            Color _color;
            Math::Point3D _angle;
            Math::Axis _axis;
            double _position;
    };
}
