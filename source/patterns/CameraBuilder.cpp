/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** CameraBuilder
*/

#include "CameraBuilder.hpp"

// Methods
RayTracer::CameraBuilder &RayTracer::CameraBuilder::addFOV(double fov)
{
    this->_fov = fov;
    return *this;
}

RayTracer::CameraBuilder &RayTracer::CameraBuilder::addOrigin(const Math::Point3D &origin)
{
    this->_origin = origin;
    return *this;
}

RayTracer::CameraBuilder &RayTracer::CameraBuilder::addScreen(const Math::Rectangle3D &screen)
{
    this->_screen = screen;
    return *this;
}

RayTracer::CameraBuilder &RayTracer::CameraBuilder::addRotation(const Math::Vector3D &rotation)
{
    this->_rotation = rotation;
    return *this;
}

RayTracer::CameraBuilder &RayTracer::CameraBuilder::addResolution(const Math::Point2D &resolution)
{
    this->_resolution = resolution;
    return *this;
}

// Builder
std::shared_ptr<RayTracer::Camera> RayTracer::CameraBuilder::build(void)
{
    return std::make_shared<RayTracer::Camera>(this->_fov, this->_origin, this->_rotation, this->_resolution);
}
