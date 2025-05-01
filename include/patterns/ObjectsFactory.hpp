/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ObjectsFactory
*/

#pragma once

// Libraries
#include <map>
#include <memory>
#include <functional>
#include <string>

// Headers
#include "IPrimitives.hpp"
#include "Sphere.hpp"
#include "Cylinder.hpp"

namespace RayTracer
{
    class ObjectsFactory
    {
        public:
            // Constructors
            ObjectsFactory();

            // Methods
            std::shared_ptr<IPrimitives> createObject(const std::string &type);

        private:
            // Factory

            static std::shared_ptr<IPrimitives> createSphere(void);
            static std::shared_ptr<IPrimitives> createCylinder(void);
            std::map<std::string, std::function<std::shared_ptr<IPrimitives> (void)>> _factory;
    };
}
