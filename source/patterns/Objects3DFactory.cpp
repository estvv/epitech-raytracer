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
