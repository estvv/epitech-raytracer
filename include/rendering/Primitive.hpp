/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Primitive
*/

#pragma once

// Headers
#include "IPrimitives.hpp"
#include "PluginsLoader.hpp"

namespace RayTracer
{
    class Primitive
    {
        public:
            // Constructors
            Primitive(const std::shared_ptr<PluginsLoader> &loader, const std::shared_ptr<IPrimitives> &primitive);

            // Destructors
            ~Primitive();

            // Operators
            operator bool(void) const;
            IPrimitives *operator->(void) const;

            // Getters
            std::shared_ptr<IPrimitives> getPrimitive(void) const;
            std::shared_ptr<PluginsLoader> getLoader(void) const;

        private:
            std::shared_ptr<PluginsLoader> _loader;
            std::shared_ptr<IPrimitives> _primitive;
    };
};
