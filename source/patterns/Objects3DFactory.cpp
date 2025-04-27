/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Objects3DFactory
*/

#include "Objects3DFactory.hpp"

// Constructors
RayTracer::Objects3DFactory::Objects3DFactory()
{
    this->_factory["sphere"] = &Objects3DFactory::createSphere;
    this->_factory["cylinder"] = &Objects3DFactory::createCylinder;
}

// Methods
std::shared_ptr<RayTracer::IObjects3D> RayTracer::Objects3DFactory::createPrimitive(const std::string &type)
{
    return this->_factory.find(type)->second();
}

// Factory
std::shared_ptr<RayTracer::IObjects3D> RayTracer::Objects3DFactory::createSphere(void)
{
    return std::make_shared<RayTracer::Sphere>();
}

std::shared_ptr<RayTracer::IObjects3D> RayTracer::Objects3DFactory::createCylinder(void)
{
    return std::make_shared<RayTracer::Cylinder>();
}
