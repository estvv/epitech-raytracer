/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shading
*/

#pragma once

#include "Math.hpp"
#include "Color.hpp"
#include "IPrimitives.hpp"
#include <memory>

namespace RayTracer
{
    class Shading
    {
        public:
            // Constructors
            Shading();
            Shading(const Math::Point3D &hit, const Math::Vector3D &normal, const Math::Vector3D &view, const Math::Vector3D &light, const Color &lightColor, const Color &baseColor, double ambient, double depth, bool shadow, const std::shared_ptr<IPrimitives> &selfPrim);

            // Destructors
            ~Shading();

            // Getters
            const Math::Point3D &getHitPoint(void) const;
            const Math::Vector3D &getNormal(void) const;
            const Math::Vector3D &getViewDir(void) const;
            const Math::Vector3D &getLightDir(void) const;
            const Color &getBaseColor(void) const;
            const Color &getLightColor(void) const;
            double getAmbient(void) const;
            double getDepth(void) const;
            bool isInShadow(void) const;
            const std::shared_ptr<IPrimitives> &getSelfPrim(void) const;

        private:
            Math::Point3D _hitPoint;
            Math::Vector3D _normal;
            Math::Vector3D _viewDir;
            Math::Vector3D _lightDir;
            Color _lightColor;
            Color _baseColor;
            double _ambient;
            double _depth;
            bool _inShadow;
            std::shared_ptr<RayTracer::IPrimitives> _selfPrim;
    };
};
