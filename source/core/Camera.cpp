/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

// Headers
#include "Camera.hpp"

// Constructors
RayTracer::Camera::Camera()
{
    this->_origin = math::Point3D(0, 0, 0);

    math::Vector3D bottom(2, 0, 0);
    math::Vector3D left(0, 2, 0);
    math::Point3D origin = this->_origin - bottom / 2 - left / 2 + math::Vector3D(0, 0, -1);

    this->_screen = math::Rectangle3D(origin, bottom, left);
}

// Destructors
RayTracer::Camera::~Camera()
{
}

// Method
RayTracer::Ray RayTracer::Camera::ray(double u, double v)
{
    math::Point3D p = this->_screen.pointAt(u, v);
    math::Vector3D d = p - this->_origin;

    return Ray(this->_origin, d);
}
