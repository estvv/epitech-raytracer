/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** SphereBuilder
*/

#pragma once

#include "Point3D.hpp"
#include "Objects3DFactory.hpp"
#include "Sphere.hpp"
#include "Objects3DBuilder.hpp"

namespace RayTracer
{
    class SphereBuilder
    {
        public:
            // Constructors
            SphereBuilder();

            // Methods
            SphereBuilder &setCenter(const RayTracer::Math::Point3D &origin);
            SphereBuilder &setRadius(double radius);

            // Builder
            std::shared_ptr<IObjects3D> build(void);

        private:
            double _radius;
            RayTracer::Math::Point3D _origin;
            RayTracer::Objects3DFactory _factory;
    };
};
