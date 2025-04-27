/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

// Headers
#include "Camera.hpp"

// Constructors

RayTracer::Camera::Camera() : _resolution(1920, 1080)
{
    this->_origin = Math::Point3D(0, 0, 0);

    Math::Vector3D bottom(2, 0, 0);
    Math::Vector3D left(0, 2, 0);
    Math::Point3D origin = this->_origin - bottom / 2 - left / 2 + Math::Vector3D(0, 0, -1);

    this->_screen = Math::Rectangle3D(origin, bottom, left);
}

RayTracer::Camera::Camera(double fov, Math::Point3D origin, Math::Vector3D rotation, Math::Point2D resolution)
{
    double aspectRatio = resolution.getX() / resolution.getY();
    double theta = fov * M_PI / 180.0;
    double height = 2.0 * std::tan(theta / 2.0);
    double width = aspectRatio * height;
    Math::Vector3D bottom(width, 0, 0);
    Math::Vector3D left(0, height, 0);
    Math::Point3D screenOrigin = origin - bottom / 2 - left / 2 + Math::Vector3D(0, 0, -1);

    this->_origin = origin;
    this->_rotation = rotation;
    this->_resolution = resolution;
    this->_fov = fov;
    this->_screen = Math::Rectangle3D(screenOrigin, bottom, left);
}

// Destructors
RayTracer::Camera::~Camera()
{
}

// Getters
double RayTracer::Camera::fov(void)
{
    return this->_fov;
}

RayTracer::Math::Point3D RayTracer::Camera::origin(void)
{
    return this->_origin;
}

RayTracer::Math::Vector3D RayTracer::Camera::rotation(void)
{
    return this->_rotation;
}

RayTracer::Math::Rectangle3D RayTracer::Camera::screen(void)
{
    return this->_screen;
}

RayTracer::Math::Point2D RayTracer::Camera::resolution(void)
{
    return this->_resolution;
}

// Method
RayTracer::Ray RayTracer::Camera::ray(double u, double v)
{
    Math::Point3D p = this->_screen.pointAt(u, v);
    Math::Vector3D d = p - this->_origin;

    return Ray(this->_origin, d);
}
