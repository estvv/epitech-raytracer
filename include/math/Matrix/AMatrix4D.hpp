/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Matrix4D.hpp
*/

#pragma once

// Libraries
#include <ostream>
#include <array>
#include <vector>

// Headers
#include "IMatrix4D.hpp"

namespace RayTracer
{
    namespace Math
    {
        class AMatrix4D : public virtual IMatrix4D
        {
            public:
                // Constructors
                AMatrix4D();
                AMatrix4D(Vector4D v0, Vector4D v1, Vector4D v2, Vector4D v3);

                // Destructors
                ~AMatrix4D();

                // Getters
                const std::array<RayTracer::Math::Vector4D, 4> &getMatrix() const;

                // Operators
                AMatrix4D operator*(const AMatrix4D &other) const;

                // Methods
                RayTracer::Math::Vector3D applyInvertedMatrix(const RayTracer::Math::Vector3D &vector) const;
                RayTracer::Math::Vector3D applyMatrix(const RayTracer::Math::Vector3D &vector) const;
                RayTracer::Math::Point3D applyInvertedMatrix(const RayTracer::Math::Point3D &point) const;
                RayTracer::Math::Point3D applyMatrix(const RayTracer::Math::Point3D &point) const;

            protected:
                std::array<Vector4D, 4> _matrix;
        };
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Math::AMatrix4D &vector);
};
