/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** PlaneBuilder.hpp
*/

#pragma once

// Headers
#include "Plane.hpp"
#include "Point3D.hpp"
#include "ObjectsFactory.hpp"

namespace RayTracer
{
    class PlaneBuilder
    {
        public:
            // Constructors
            PlaneBuilder();

            // Methods
            PlaneBuilder &addColor(const Color &color);
            PlaneBuilder &addAxis(Math::Axis axis);
            PlaneBuilder &addAngle(Math::Point3D angle);
            PlaneBuilder &addPostion(double position);

            // Builder
            std::shared_ptr<IPrimitives> build(void);

        private:
            Color _color;
            double _position;
            Math::Point3D _angle;
            Math::Axis _axis;
    };
};
