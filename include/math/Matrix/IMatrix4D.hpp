/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IMatrix4D.hpp
*/

#pragma once
#include <array>
#include <ostream>
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace RayTracer
{
    namespace Math
    {
        class IMatrix4D
        {
            public:
                // Destructors
                virtual ~IMatrix4D() = default;

                // Getters
                virtual const std::array<Vector4D, 4> &getMatrix() const = 0;

                // Methods
                virtual RayTracer::Math::Vector3D applyInvertedMatrix(const RayTracer::Math::Vector3D &vector) const = 0;
                virtual RayTracer::Math::Vector3D applyMatrix(const RayTracer::Math::Vector3D &vector) const = 0;
                virtual RayTracer::Math::Point3D applyInvertedMatrix(const RayTracer::Math::Point3D &vector) const = 0;
                virtual RayTracer::Math::Point3D applyMatrix(const RayTracer::Math::Point3D &vector) const = 0;
        };
    }
}
