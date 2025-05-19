/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Tetrahedron
*/

#pragma once

// Libraries
#include <cmath>
#include <vector>
#include <map>
#include <memory>
#include <functional>

// Headers
#include "Point3D.hpp"
#include "IPrimitives.hpp"
#include "Color.hpp"
#include "AttributesManager.hpp"
#include "RotationMatrix.hpp"
#include "Logger.hpp"

// Macros
#define EPSILON 1e-4

namespace RayTracer
{
    class Tetrahedron : public virtual IPrimitives
    {
        public:
            // Constructors
            Tetrahedron();
            Tetrahedron(Color color, Math::Point3D centroid, Math::Axis axis, std::string material, std::string texture, double scale);
            Tetrahedron(const Tetrahedron &tetrahedron);
            Tetrahedron(Tetrahedron &&tetrahedron);

            // Destructors
            ~Tetrahedron();

            // Operators
            Tetrahedron &operator=(const Tetrahedron &tetrahedron);
            Tetrahedron &operator=(Tetrahedron &&tetrahedron);

            bool operator==(const Tetrahedron &tetrahedron) const;
            bool operator!=(const Tetrahedron &tetrahedron) const;

            // Getters
            Math::Point3D getCentroid(void) const;
            Color getColor(void) const;
            std::string getType(void) const;
            std::string getMaterial(void) const;
            std::string getTexture(void) const;
            Math::Axis getAxis(void) const;

            // Setters
            void setCentroid(Math::Point3D centroid);
            void setColor(Color color);
            void setRotation(const Math::RotationMatrix &angle);
            void setAxis(const Math::Axis &axis);
            void setMaterial(const std::string &material);
            void setTexture(const std::string &texture);
            void setScale(double scale);

            // Methods
            void scaling(void);
            Math::Vector3D normalAt(const Math::Point3D &point) const;
            double getHitDistance(const RayTracer::Ray &ray) const;
            std::pair<double, double> getUV(Math::Point3D &point) const;
            Math::RotationMatrix getMatrix(void);
            void display(void);

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);

            private:
                Color _color;
                Math::Point3D _a;
                Math::Point3D _b;
                Math::Point3D _c;
                Math::Point3D _d;
                Math::Point3D _centroid;
                Math::RotationMatrix _rotationMatrix;
                mutable std::tuple<Math::Point3D, Math::Point3D, Math::Point3D> _lastFace;
                Math::Axis _axis;
                std::string _material;
                std::string _texture;
                double _scale;
                AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const RayTracer::Tetrahedron &tetrahedron);
}
