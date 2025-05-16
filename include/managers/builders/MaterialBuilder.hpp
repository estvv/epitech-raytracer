/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** MaterialBuilder
*/

#pragma once

// Libraries
#include <memory>

// Headers
#include "Material.hpp"
#include "Lambert.hpp"
#include "Phong.hpp"

namespace RayTracer
{
    class MaterialBuilder
    {
        public:
            // Constructors
            MaterialBuilder() = default;

            // Destructors
            ~MaterialBuilder() = default;

            // Methods
            MaterialBuilder &addModels(std::vector<std::shared_ptr<Models::Model>> models);
            MaterialBuilder &addReflection(double reflectivity, double fuzz);
            MaterialBuilder &addRefraction(double refractivity, double ior);
            MaterialBuilder &addTransparency(double transparency);

            // Builder
            std::shared_ptr<Material> build(void);

        private:
            std::vector<std::shared_ptr<Models::Model>> _models;
            double _reflectivity;
            double _fuzz;
            double _refractivity;
            double _ior;
            double _transparency;
    };
};
