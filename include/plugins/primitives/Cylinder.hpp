/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder
*/

#pragma once

// Libraries
#include <cmath>
#include <vector>
#include <memory>
#include <iostream>

// Headers
#include "Point3D.hpp"
#include "IPrimitives.hpp"
#include "Color.hpp"
#include "AttributesManager.hpp"
#include "Logger.hpp"

namespace RayTracer
{
    class Cylinder : public virtual IPrimitives
    {
        public:
            // Constructors
            Cylinder();
            Cylinder(Color color, double radius, double height, Math::Point3D center);
            Cylinder(const Cylinder &cylinder);
            Cylinder(Cylinder &&cylinder);

            // Destructors
            ~Cylinder();

            // Operators
            Cylinder &operator=(const Cylinder &cylinder);
            Cylinder &operator=(Cylinder &&cylinder);

            bool operator==(const Cylinder &cylinder) const;
            bool operator!=(const Cylinder &cylinder) const;

            // Getters
            Color getColor(void) const;
            double getRadius(void) const;
            double getHeight(void) const;
            Math::Point3D getCenter(void) const;
            std::string getType(void) const;
            Math::Axis getAxis(void) const;

            // Setters
            void setColor(const Color &color);
            void setRadius(const double &radius);
            void setHeight(const double &height);
            void setCenter(const Math::Point3D &center);
            void setRotation(const double &rotation);
            void setAxis(const Math::Axis &axis);

            // Methods
            Math::Vector3D normalAt(const Math::Point3D &point) const;
            double getHitDistance(const RayTracer::Ray &ray) const;

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);
            void rotation(void);

        private:
            Color _color;
            double _radius;
            double _height;
            double _rotation;
            Math::Axis _axis;
            Math::Point3D _center;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const RayTracer::Cylinder &cylinder);
};
