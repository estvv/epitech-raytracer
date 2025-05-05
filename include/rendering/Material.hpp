/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Material
*/

#pragma once

// Headers
#include "IMaterials.hpp"
#include "PluginsLoader.hpp"

namespace RayTracer
{
    class Material
    {
        public:
            // Constructors
            Material(const std::shared_ptr<PluginsLoader> &loader, const std::shared_ptr<IMaterials> &material);

            // Destructors
            ~Material();

            // Operators
            operator bool(void) const;
            IMaterials *operator->(void) const;

            // Getters
            std::shared_ptr<IMaterials> getMaterial(void) const;
            std::shared_ptr<PluginsLoader> getLoader(void) const;

        private:
            std::shared_ptr<PluginsLoader> _loader;
            std::shared_ptr<IMaterials> _material;
    };
};
