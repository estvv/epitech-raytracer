/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Pyramid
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
#include "Logger.hpp"

// Macros
#define EPSILON 1e-4

namespace RayTracer
{
    class Pyramid : public virtual IPrimitives
    {
        public:
            // Constructors
            Pyramid();
            Pyramid(Color color, Math::Point3D centroid, Math::Axis axis, double rotation, std::string material);
            Pyramid(const Pyramid &pyramid);
            Pyramid(Pyramid &&pyramid);

            // Destructors
            ~Pyramid();

            // Operators
            Pyramid &operator=(const Pyramid &pyramid);
            Pyramid &operator=(Pyramid &&pyramid);

            bool operator==(const Pyramid &pyramid) const;
            bool operator!=(const Pyramid &pyramid) const;

            // Getters
            Math::Point3D getCentroid(void) const;
            Color getColor(void) const;
            std::string getType(void) const;
            Math::Axis getAxis(void) const;
            std::string getMaterial(void) const;
            double getRotation(void) const;

            // Setters
            void setCentroid(Math::Point3D centroid);
            void setColor(Color color);
            void setRotation(const double &angle);
            void setAxis(const Math::Axis &axis);
            void setMaterial(std::string material);

            // Methods
            Math::Vector3D normalAt(const Math::Point3D &point) const;
            double getHitDistance(const RayTracer::Ray &ray) const;
            void display(void);
            void rotation(void);

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);

            private:
                Color _color;
                Math::Point3D _a;
                Math::Point3D _b;
                Math::Point3D _c;
                Math::Point3D _d;
                Math::Point3D _e;
                Math::Point3D _centroid;
                mutable std::tuple<Math::Point3D, Math::Point3D, Math::Point3D> _lastFace;
                double _rotation;
                Math::Axis _axis;
                std::string _material;
                AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const RayTracer::Pyramid &pyramid);
}
