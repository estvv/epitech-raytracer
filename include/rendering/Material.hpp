/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Material
*/

#pragma once

// Headers
#include "IMaterials.hpp"
#include "PluginsManager.hpp"

namespace RayTracer
{
    class Material
    {
        public:
            // Constructors
            Material(const std::shared_ptr<PluginsManager> &loader, const std::shared_ptr<IMaterials> &material);

            // Destructors
            ~Material();

            // Operators
            operator bool(void) const;

            // Getters
            std::shared_ptr<IMaterials> getMaterial(void) const;
            std::shared_ptr<PluginsManager> getLoader(void) const;

        private:
            std::shared_ptr<PluginsManager> _loader;
            std::shared_ptr<IMaterials> _material;
    };
};
