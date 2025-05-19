/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** RotationMatrix.hpp
*/

#pragma once

// Headers
#include "AMatrix4D.hpp"

namespace RayTracer
{
    namespace Math
    {
        class RotationMatrix : public RayTracer::Math::AMatrix4D
        {
            public:
                // Constructors
                RotationMatrix();
                RotationMatrix(const Math::Vector3D &rotation);

                // Destructors
                ~RotationMatrix();

                // Methods
                RayTracer::Math::Point3D applyInvertedMatrix(const RayTracer::Math::Point3D &vector) const;
                RayTracer::Math::Vector3D applyInvertedMatrix(const RayTracer::Math::Vector3D &vector) const;
                RayTracer::Math::Point3D applyMatrix(const RayTracer::Math::Point3D &vector) const;
                RayTracer::Math::Vector3D applyMatrix(const RayTracer::Math::Vector3D &vector) const;

            private:
                Math::Vector3D _rotation;
        };
    };
};
