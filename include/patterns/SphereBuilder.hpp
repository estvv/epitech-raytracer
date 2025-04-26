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
#include "Objects3DFactory.hpp"

namespace RayTracer
{
    class SphereBuilder
    {
        public:
            // Constructors
            SphereBuilder();

            // Methods
            SphereBuilder &addColor(const Color &color);
            SphereBuilder &addRadius(double radius);
            SphereBuilder &addCenter(const RayTracer::Math::Point3D &origin);

            // Builder
            std::shared_ptr<IObjects3D> build(void);

        private:
            Color _color;
            double _radius;
            RayTracer::Math::Point3D _origin;
            // RayTracer::Objects3DFactory _factory;
    };
};
