/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Hit
*/

#pragma once

#include "Color.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Material.hpp"
#include "IPrimitives.hpp"

namespace RayTracer
{
    class Material;
    class Hit
    {
        public:
            // Constructors
            Hit();
            Hit(double distance, const Math::Point3D &point, const Math::Vector3D &normal, const std::shared_ptr<IPrimitives> &prim, const std::shared_ptr<Material> &mat);
            Hit(const Hit &hit);
            Hit(Hit &&hit);

            // Destructors
            ~Hit();

            // Operators
            Hit &operator=(const Hit &hit);
            Hit &operator=(Hit &&hit);

            bool operator==(const Hit &hit) const;
            bool operator!=(const Hit &hit) const;

            // Getters
            double getDistance(void) const;
            const Math::Point3D &getPoint(void) const;
            const Math::Vector3D &getNormal(void) const;
            const std::shared_ptr<IPrimitives> &getPrimitive(void) const;
            const std::shared_ptr<Material> &getMaterial(void) const;

        private:
            double _distance;
            Math::Point3D _point;
            Math::Vector3D _normal;
            std::shared_ptr<IPrimitives> _primitive;
            std::shared_ptr<Material> _material;
    };
};
