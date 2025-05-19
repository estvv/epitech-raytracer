/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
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
#include "Macros.hpp"

namespace RayTracer
{
    class Sphere : public virtual IPrimitives
    {
        public:
            // Constructors
            Sphere();
            Sphere(Color color, double radius, Math::Point3D center, std::string material, std::string texture, double scale);
            Sphere(const Sphere &sphere);
            Sphere(Sphere &&sphere);

            // Destructors
            ~Sphere();

            // Operators
            Sphere &operator=(const Sphere &sphere);
            Sphere &operator=(Sphere &&sphere);

            bool operator==(const Sphere &sphere) const;
            bool operator!=(const Sphere &sphere) const;

            // Getters
            Math::Point3D getCenter(void) const;
            double getRadius(void) const;
            Color getColor(void) const;
            std::string getMaterial(void) const;
            std::string getTexture(void) const;
            std::string getType(void) const;

            // Setters
            void setCenter(const Math::Point3D &center);
            void setRadius(double radius);
            void setColor(const Color &color);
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
                Math::Point3D _center;
                std::string _material;
                std::string _texture;
                double _scale;
                AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const RayTracer::Sphere &sphere);
};
