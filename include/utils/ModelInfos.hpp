/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ModelInfos
*/

#pragma once

// Headers
#include "Color.hpp"
#include "Vector3D.hpp"
#include "Point3D.hpp"
#include "Light.hpp"

#include <vector>

namespace RayTracer
{
    class ModelInfos
    {
        public:
            // Constructors
            ModelInfos(
                const Math::Point3D &hitPoint,
                const Math::Vector3D &normal,
                const Math::Vector3D &viewDir,
                const Math::Vector3D &lightDir,
                const Color &base,
                double ambient,
                bool inShadow
            );

            // Getters
            const Math::Point3D &getHitPoint(void) const;
            const Math::Vector3D &getNormal(void) const;
            const Math::Vector3D &getViewDir(void) const;
            const Math::Vector3D &getLightDir(void) const;
            const Color &getBaseColor(void) const;
            double getAmbient(void) const;
            bool getInShadow(void) const;

        private:
            Math::Point3D _hitPoint;
            Math::Vector3D _normal;
            Math::Vector3D _viewDir;
            Math::Vector3D _lightDir;
            Color _base;
            double _ambient;
            bool _inShadow;
    };
};
