/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

#pragma once

// Headers
#include "Rectangle3D.hpp"
#include "Point2D.hpp"
#include "Point3D.hpp"
#include "Ray.hpp"

namespace RayTracer
{
    class Camera
    {
        public:
            // Constructors
            Camera();
            Camera(double fov, Math::Point3D origin, Math::Vector3D rotation, Math::Point2D resolution);

            // Destructors
            ~Camera();

            // Getters
            double fov(void);
            Math::Point3D origin(void);
            Math::Vector3D rotation(void);
            Math::Point2D resolution(void);
            Math::Rectangle3D screen(void);

            // Method
            Ray ray(double u, double v);

        private:
            double _fov;
            Math::Point3D _origin;
            Math::Vector3D _rotation;
            Math::Point2D _resolution;
            Math::Rectangle3D _screen;
    };
};
