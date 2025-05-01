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
#include "ObjectsFactory.hpp"

namespace RayTracer
{
    class CylinderBuilder
    {
        public:
            // Constructors
            CylinderBuilder();

            // Methods
            CylinderBuilder &addColor(const Color &color);
            CylinderBuilder &addCenter(const RayTracer::Math::Point3D &origin);
            CylinderBuilder &addRadius(double radius);
            CylinderBuilder &addHeight(double height);


            // Builder
            std::shared_ptr<IPrimitives> build(void);

        private:
            Color _color;
            double _radius;
            double _height;
            RayTracer::Math::Point3D _origin;
    };
};
