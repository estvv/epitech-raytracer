/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Torus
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

// Macros
#define EPSILON 1e-4

namespace RayTracer
{
    class Torus : public virtual IPrimitives
    {
        public:
            // Constructors
            Torus();
            Torus(Color color, double centerRadius, double externRadius, Math::Point3D center, std::string material, std::string texture, double scale);
            Torus(const Torus &torus);
            Torus(Torus &&torus);

            // Destructors
            ~Torus();

            // Operators
            Torus &operator=(const Torus &torus);
            Torus &operator=(Torus &&torus);

            bool operator==(const Torus &torus) const;
            bool operator!=(const Torus &torus) const;

            // Getters
            Math::Point3D getCenter(void) const;
            double getCenterRadius(void) const;
            double getExternRadius(void) const;
            Color getColor(void) const;
            Math::Axis getAxis(void) const;
            std::string getMaterial(void) const;
            std::string getTexture(void) const;
            std::string getType(void) const;

            // Setters
            void setCenter(Math::Point3D center);
            void setCenterRadius(double radius);
            void setExternRadius(double radius);
            void setColor(Color color);
            void setAxis(Math::Axis axis);
            void setMaterial(const std::string &material);
            void setTexture(const std::string &texture);
            void setRotation(const Math::Vector3D rotation);
            void setScale(double scale);

            // Methods
            void scaling(void);
            Math::Vector3D normalAt(const Math::Point3D &point) const;
            double getHitDistance(const RayTracer::Ray &ray) const;
            std::pair<double, double> getUV(Math::Point3D &point) const;

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);
            void rotation(void);
            void display(void);

        private:
            Color _color;
            double _centerRadius;
            double _externRadius;
            Math::RotationMatrix _rotationMatrix;
            Math::Point3D _center;
            Math::Axis _axis;
            std::string _material;
            std::string _texture;
            double _scale;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const RayTracer::Torus &torus);
}
