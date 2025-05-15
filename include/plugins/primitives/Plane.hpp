/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Plane.hpp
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
    class Plane : public virtual IPrimitives
    {
        public:
            // Constructors
            Plane();
            Plane(Color color, Math::Axis axis, Math::Point3D angle, double position, double scale, std::string material, std::string texture);
            Plane(const Plane &plane);
            Plane(Plane &&plane);

            // Destructors
            ~Plane();

            // Operators
            Plane &operator=(const Plane &plane);
            Plane &operator=(Plane &&plane);

            bool operator==(const Plane &plane) const;
            bool operator!=(const Plane &plane) const;

            // Getters
            Color getColor(void) const;
            Math::Point3D getAngle(void) const;
            Math::Axis getAxis(void) const;
            double getPosition(void) const;
            std::string getMaterial(void) const;
            std::string getTexture(void) const;
            std::string getType(void) const;
            double getScale(void) const;
            
            // Setters
            void setColor(const Color &color);
            void setAngle(const Math::Point3D &point);
            void setAxis(const Math::Axis &axis);
            void setPosition(double position);
            void setMaterial(const std::string &material);
            void setScale(double scale);
            void setTexture(const std::string &texture);
            
            // Methods
            Math::Vector3D normalAt(const Math::Point3D &point) const;
            double getHitDistance(const RayTracer::Ray &ray) const;
            std::pair<double, double> getUV(Math::Point3D &point) const;

            void display(void);

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);
            void rotation(void);
        private:
            Color _color;
            Math::Point3D _angle;
            Math::Axis _axis;
            double _position;
            double _scale;
            std::string _material;
            std::string _texture;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const RayTracer::Plane &Plane);
};
