/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

#include "Scene.hpp"

// Constructors
RayTracer::Scene::Scene(Camera camera)
{
    this->_camera = camera;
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
