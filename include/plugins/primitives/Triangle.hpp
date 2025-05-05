/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Triangle.hpp
*/

#pragma once

// Libraries
#include <cmath>

// Headers
#include "Point3D.hpp"
#include "IPrimitives.hpp"
#include "Axis.hpp"
#include "Color.hpp"
#include "AttributesManager.hpp"
#include "Logger.hpp"

namespace RayTracer
{
    class Triangle : public virtual IPrimitives
    {
        public:
            // Constructors
            Triangle();
            Triangle(Color color, Math::Axis axis, Math::Point3D a, Math::Point3D b, Math::Point3D c, double position);
            Triangle(const Triangle &plane);
            Triangle(Triangle &&plane);

            // Destructors
            ~Triangle();

            // Operators
            Triangle &operator=(const Triangle &plane);
            Triangle &operator=(Triangle &&plane);

            bool operator==(const Triangle &plane) const;
            bool operator!=(const Triangle &plane) const;

            // Getters
            Color getColor(void) const;
            Math::Point3D getA(void) const;
            Math::Point3D getB(void) const;
            Math::Point3D getC(void) const;
            Math::Axis getAxis(void) const;
            double getPosition(void) const;
            std::string getType(void) const;

            // Setters
            void setColor(const Color &color);
            void setA(const Math::Point3D &point);
            void setB(const Math::Point3D &point);
            void setC(const Math::Point3D &point);
            void setAxis(const Math::Axis &axis);
            void setPosition(const double &position);

            // Methods
            Math::Vector3D normalAt(const Math::Point3D &point) const;
            double getHitDistance(const RayTracer::Ray &ray) const;

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);

        private:
            Color _color;
            Math::Point3D _a;
            Math::Point3D _b;
            Math::Point3D _c;
            Math::Axis _axis;
            double _position;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const RayTracer::Triangle &Plane);
};
