/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ObjectsFactory
*/

#include "ObjectsFactory.hpp"

// Constructors
RayTracer::ObjectsFactory::ObjectsFactory()
{
    this->_factory["sphere"] = &ObjectsFactory::createSphere;
}

// Methods
std::shared_ptr<RayTracer::IObjects> RayTracer::ObjectsFactory::createObject(const std::string &type)
{
    return this->_factory.find(type)->second();
}

// Factory
std::shared_ptr<RayTracer::IObjects> RayTracer::ObjectsFactory::createSphere(void)
{
    return std::make_shared<RayTracer::Sphere>();
}
