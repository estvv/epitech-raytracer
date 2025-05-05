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
#include "Logger.hpp"

namespace RayTracer
{
    class Camera
    {
        public:
            // Constructors
            Camera();
            Camera(double fov, Math::Point3D origin, Math::Vector3D rotation, Math::Point2D resolution);
            Camera(const Camera &camera);
            Camera(Camera &&camera);

            // Destructors
            ~Camera();

            // Operators
            Camera &operator=(const Camera &camera);
            Camera &operator=(Camera &&camera);
            bool operator==(const Camera &camera);
            bool operator!=(const Camera &camera);

            // Getters
            double getFov(void) const;
            Math::Point3D getOrigin(void) const;
            Math::Vector3D getRotation(void) const;
            Math::Point2D getResolution(void) const;
            Math::Rectangle3D getScreen(void) const;

            // Setters
            void setFov(const double &fov);
            void setOrigin(const Math::Point3D &origin);
            void setRotation(const Math::Vector3D &rotation);
            void setResolution(const Math::Point2D &resolution);
            void setScreen(const Math::Rectangle3D &screen);

            // Method
            Ray ray(double u, double v);

        private:
            double _fov;
            Math::Point3D _origin;
            Math::Vector3D _rotation;
            Math::Point2D _resolution;
            Math::Rectangle3D _screen;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Camera &camera);
};
