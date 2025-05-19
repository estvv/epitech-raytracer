/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Primitive
*/

#pragma once

// Headers
#include "IPrimitives.hpp"
#include "PrimitiveFactory.hpp"

namespace RayTracer
{
    class Primitive
    {
        public:
            // Constructors
            Primitive(const std::shared_ptr<PrimitiveFactory> &loader, const std::shared_ptr<IPrimitives> &primitive);

            // Destructors
            ~Primitive();

            // Operators
            operator bool(void) const;

            // Getters
            std::shared_ptr<IPrimitives> getPrimitive(void) const;
            std::shared_ptr<PrimitiveFactory> getLoader(void) const;

        private:
            std::shared_ptr<PrimitiveFactory> _loader;
            std::shared_ptr<IPrimitives> _primitive;
    };
};
