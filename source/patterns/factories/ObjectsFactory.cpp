/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Objects3DFactory
*/

#include "ObjectsFactory.hpp"

// Constructors
RayTracer::ObjectsFactory::ObjectsFactory()
{
    this->_factory["sphere"] = &ObjectsFactory::createSphere;
    this->_factory["cylinder"] = &ObjectsFactory::createCylinder;
}

// Methods
std::shared_ptr<RayTracer::IPrimitives> RayTracer::ObjectsFactory::createObject(const std::string &type)
{
    return this->_factory.find(type)->second();
}

// Factory
std::shared_ptr<RayTracer::IPrimitives> RayTracer::ObjectsFactory::createSphere(void)
{
    return std::make_shared<RayTracer::Sphere>();
}

std::shared_ptr<RayTracer::IPrimitives> RayTracer::ObjectsFactory::createCylinder(void)
{
    return std::make_shared<RayTracer::Cylinder>();
}
