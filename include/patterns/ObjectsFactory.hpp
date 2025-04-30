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
#include "IObjects.hpp"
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
            std::shared_ptr<IObjects> createObject(const std::string &type);

        private:
            // Factory

            static std::shared_ptr<IObjects> createSphere(void);
            static std::shared_ptr<IObjects> createCylinder(void);
            std::map<std::string, std::function<std::shared_ptr<IObjects> (void)>> _factory;
    };
}
