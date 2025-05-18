/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Matrix4D.hpp
*/

#pragma once

// Libraries
#include <ostream>
#include "IMatrix4D.hpp"
#include <array>
#include <vector>

namespace RayTracer
{
    namespace Math
    {
        class AMatrix4D : public virtual IMatrix4D
        {
            public:
                AMatrix4D();
                AMatrix4D(Vector4D v0, Vector4D v1, Vector4D v2, Vector4D v3);
                ~AMatrix4D();

                RayTracer::Math::Vector3D &applyInvertedMatrix(const RayTracer::Math::Vector3D &vector) const override;
                RayTracer::Math::Vector3D &applyMatrix(const RayTracer::Math::Vector3D &vector) const override;
                AMatrix4D operator*(const AMatrix4D &other) const;
                RayTracer::Math::Point3D &applyInvertedMatrix(const RayTracer::Math::Point3D &point) const override;
                RayTracer::Math::Point3D &applyMatrix(const RayTracer::Math::Point3D &point) const override;

                const std::array<RayTracer::Math::Vector4D, 4> &getMatrix() const final;
            protected:
                std::array<Vector4D, 4> _matrix;
        };
    }
    std::ostream &operator<<(std::ostream &os, const Math::AMatrix4D &vector);
}