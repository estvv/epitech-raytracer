/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** SphereBuilder
*/

#pragma once

// Headers
#include "Sphere.hpp"
#include "Point3D.hpp"
#include "ObjectsFactory.hpp"

namespace RayTracer
{
    class SphereBuilder
    {
        public:
            // Methods
            SphereBuilder &addColor(const Color &color);
            SphereBuilder &addRadius(double radius);
            SphereBuilder &addCenter(const Math::Point3D &center);

            // Builder
            std::shared_ptr<IPrimitives> build(void);

        private:
            Color _color;
            double _radius;
            Math::Point3D _center;
            ObjectsFactory _factory;
    };
};
