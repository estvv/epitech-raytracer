/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Objects3DFactory
*/

#pragma once

// Libraries
#include <map>
#include <memory>
#include <functional>
#include <string>

// Headers
#include "IObjects3D.hpp"
#include "Sphere.hpp"
#include "Cylinder.hpp"

namespace RayTracer
{
    class Objects3DFactory
    {
        public:
            // Constructors
            Objects3DFactory();

            // Methods
            std::shared_ptr<IObjects3D> createPrimitive(const std::string &type);

        private:
            // Factory
            static std::shared_ptr<IObjects3D> createSphere(void);
            static std::shared_ptr<IObjects3D> createCylinder(void);

            std::map<std::string, std::function<std::shared_ptr<IObjects3D> (void)>> _factory;
    };
}
