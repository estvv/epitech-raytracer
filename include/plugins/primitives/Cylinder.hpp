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
            Cylinder(Color color, double radius, Math::Point3D center, std::string material, std::string texture, double scale);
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
            Math::Point3D getCenter(void) const;
            std::string getMaterial(void) const;
            std::string getType(void) const;
            std::string getTexture(void) const;
            Math::Axis getAxis(void) const;

            // Setters
            void setColor(const Color &color);
            void setRadius(double radius);
            void setCenter(const Math::Point3D &center);
            void setRotation(const Math::Vector3D rotation);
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
            double _radius;
            Math::RotationMatrix _rotationMatrix;
            Math::Axis _axis;
            Math::Point3D _center;
            std::string _material;
            std::string _texture;
            double _scale;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const RayTracer::Cylinder &cylinder);
};
