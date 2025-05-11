/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Material
*/

#pragma once

// Libraries
#include <memory>
#include <vector>

// Headers
#include "Color.hpp"
#include "Lambert.hpp"
#include "Phong.hpp"
#include "Model.hpp"
#include "Ray.hpp"
#include "Tracer.hpp"
#include "Hit.hpp"

namespace RayTracer
{
    class Tracer;
    class Hit;

    class Material
    {
        public:
            // Constructors
            Material();
            Material(const std::vector<std::shared_ptr<Models::Model>> &models, double reflectivity, double fuzz, double refractivity, double ior, double transparency = 0);

            // Destructors
            ~Material();

            // Getters
            std::vector<std::shared_ptr<Models::Model>> getModels(void) const;
            double getReflectivity(void) const;
            double getFuzz(void) const;
            double getRefractivity(void) const;
            double getIOR(void) const;
            double getTransparency(void) const;

            // Methods
            Color applyModels(const Shading &shading, const std::shared_ptr<Hit> &hit, const Tracer &tracer, int depth) const;
            void display(void) const;
            Color applyReflectivity(const Shading &shading, const std::shared_ptr<Hit> &hit, const Tracer &tracer, const Color &color, int depth) const;
            Color applyRefractivity(const Shading &shading, const std::shared_ptr<Hit> &hit, const Tracer &tracer, const Color &color, int depth) const;
            Color applyTransparency(const Shading &shading, const std::shared_ptr<Hit> &hit, const Tracer &tracer, const Color &color, int depth) const;

        private:
            double _reflectivity;
            double _fuzz;
            double _refractivity;
            double _ior;
            double _transparency;
            std::vector<std::shared_ptr<Models::Model>> _models;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Material &material);
};
