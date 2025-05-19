/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** limitedCone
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
#include "Equation.hpp"
#include "RotationMatrix.hpp"

// Macros
#define EPSILON 1e-4

namespace RayTracer
{
    class limitedCone : public virtual IPrimitives
    {
        public:
            // Constructors
            limitedCone();
            limitedCone(Color color, double radius, double height, double rotation, Math::Point3D center, Math::Axis axis, std::string material, std::string texture, double scale);
            limitedCone(const limitedCone &cone);
            limitedCone(limitedCone &&cone);

            // Destructors
            ~limitedCone();

            // Operators
            limitedCone &operator=(const limitedCone &cone);
            limitedCone &operator=(limitedCone &&cone);

            bool operator==(const limitedCone &cone) const;
            bool operator!=(const limitedCone &cone) const;

            // Getters
            Color getColor(void) const;
            Math::Point3D getCenter(void) const;
            double getRadius(void) const;
            double getHeight(void) const;
            std::string getType(void) const;
            std::string getMaterial(void) const;
            std::string getTexture(void) const;
            Math::Axis getAxis(void) const;

            // Setters
            void setCenter(Math::Point3D center);
            void setRadius(double radius);
            void setHeight(double radius);
            void setColor(Color color);
            void setRotation(const Math::Vector3D rotation);
            void setMaterial(const std::string &material);
            void setTexture(const std::string &texture);
            void setAxis(const Math::Axis &axis);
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
    std::ostream &operator<<(std::ostream &os, const RayTracer::limitedCone &cone);
}
