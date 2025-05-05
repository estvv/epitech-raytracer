/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** CameraBuilder
*/

#pragma once

#include "Camera.hpp"
#include <memory>

namespace RayTracer
{
    class CameraBuilder
    {
        public:
            // Constructors
            CameraBuilder() = default;

            // Methods
            CameraBuilder &addFOV(double fov);
            CameraBuilder &addOrigin(const Math::Point3D &origin);
            CameraBuilder &addScreen(const Math::Rectangle3D &screen);
            CameraBuilder &addRotation(const Math::Vector3D &rotation);
            CameraBuilder &addResolution(const Math::Point2D &resolution);

            // Builder
            std::shared_ptr<Camera> build(void);

        private:
            double _fov;
            Math::Point3D _origin;
            Math::Vector3D _rotation;
            Math::Point2D _resolution;
            Math::Rectangle3D _screen;
    };
};
