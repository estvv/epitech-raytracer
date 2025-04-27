/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** CylinderBuilder
*/

#pragma once

// Headers
#include "Cylinder.hpp"
#include "Point3D.hpp"
#include "Objects3DFactory.hpp"

namespace RayTracer
{
    class CylinderBuilder
    {
        public:
            // Constructors
            CylinderBuilder();

            // Methods
            CylinderBuilder &setCenter(const RayTracer::Math::Point3D &origin);
            CylinderBuilder &setRadius(double radius);
            CylinderBuilder &setHeight(double height);


            // Builder
            std::shared_ptr<IObjects3D> build(void);

        private:
            double _radius;
            double _height;
            RayTracer::Math::Point3D _origin;
            RayTracer::Objects3DFactory _factory;
    };
};
