/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** limitedCylinder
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
#include "RotationMatrix.hpp"
#include "Logger.hpp"

namespace RayTracer
{
    class limitedCylinder : public virtual IPrimitives
    {
        public:
            // Constructors
            limitedCylinder();
            limitedCylinder(Color color, double radius, double height, Math::Point3D center, std::string material, std::string texture, double scale);
            limitedCylinder(const limitedCylinder &cylinder);
            limitedCylinder(limitedCylinder &&cylinder);

            // Destructors
            ~limitedCylinder();

            // Operators
            limitedCylinder &operator=(const limitedCylinder &cylinder);
            limitedCylinder &operator=(limitedCylinder &&cylinder);

            bool operator==(const limitedCylinder &cylinder) const;
            bool operator!=(const limitedCylinder &cylinder) const;

            // Getters
            Color getColor(void) const;
            double getRadius(void) const;
            double getHeight(void) const;
            Math::Point3D getCenter(void) const;
            std::string getMaterial(void) const;
            std::string getType(void) const;
            std::string getTexture(void) const;
            Math::Axis getAxis(void) const;
            double getRotation(void) const;

            // Setters
            void setColor(const Color &color);
            void setRadius(double radius);
            void setHeight(double height);
            void setCenter(const Math::Point3D &center);
            void setRotation(const Math::Vector3D &rotation);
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
            double _height;
            double _rotation;
            Math::RotationMatrix _rotationMatrix;
            Math::Axis _axis;
            Math::Point3D _center;
            std::string _material;
            std::string _texture;
            double _scale;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const RayTracer::limitedCylinder &cylinder);
};
