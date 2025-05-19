/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Tracer
*/

#pragma once

#include "Scene.hpp"
#include "Color.hpp"
#include "Ray.hpp"
#include "Macros.hpp"
#include "Material.hpp"
#include "Light.hpp"
#include "Primitive.hpp"
#include "Material.hpp"

#include "Hit.hpp"
#include "Result.hpp"
#include "IPrimitives.hpp"


namespace RayTracer
{
    class Scene;
    class Result;

    class Tracer
    {
        public:
            // Constructors
            Tracer(const std::shared_ptr<Scene> &scene);

            // Destructors
            ~Tracer();

            // Methods
            Result trace(const std::shared_ptr<IPrimitives> &hitPrim, const Ray &ray, int depth) const;
            Color getSkyColor(const Ray &ray) const;
            double computeAmbientOcclusion(const Math::Point3D &hitPoint, const Math::Vector3D &normal, const std::shared_ptr<IPrimitives> &selfPrim) const;
            Color computeColorBleed(const Math::Point3D &hitPoint, const Math::Vector3D &normal, const std::shared_ptr<IPrimitives> &selfPrim) const;

        private:
            std::shared_ptr<Scene> _scene;
    };
};
