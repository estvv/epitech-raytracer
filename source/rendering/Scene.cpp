/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

#include "Scene.hpp"

// Constructors
RayTracer::Scene::Scene(Camera camera,  std::vector<std::shared_ptr<RayTracer::IObjects3D>> Objects3D)
{
    this->_camera = camera;
    this->_Objects3D = Objects3D;
}

RayTracer::Scene::Scene(const Scene &other)
{
    this->_camera = other._camera;
}

// Destructors
RayTracer::Scene::~Scene()
{
}

// Operators
RayTracer::Scene &RayTracer::Scene::operator=(const RayTracer::Scene &other)
{
    this->_camera = other._camera;
    return *this;
}

// Getters
RayTracer::Camera RayTracer::Scene::camera(void)
{
    return this->_camera;
}

std::vector<std::shared_ptr<RayTracer::IObjects3D>> RayTracer::Scene::Objects3D(void)
{
    return this->_Objects3D;
}
