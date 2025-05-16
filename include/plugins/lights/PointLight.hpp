/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PointLight
*/

#pragma once

// Libraries
#include <memory>

// Headers
#include "ILights.hpp"
#include "Point3D.hpp"
#include "Object.hpp"
#include "AttributesManager.hpp"
#include "Logger.hpp"

namespace RayTracer
{
    class PointLight : public virtual ILights
    {
        public:
            // Constructors
            PointLight();
            PointLight(Math::Point3D origin, Color color);
            PointLight(const PointLight &light);
            PointLight(PointLight &&light);

            // Destructors
            ~PointLight();

            // Operators
            PointLight &operator=(const PointLight &light);
            PointLight &operator=(PointLight &&light);

            bool operator==(const PointLight &light);
            bool operator!=(const PointLight &light);

            // Getters
            Math::Point3D getOrigin(void) const;
            Color getColor(void) const;

            // Setters
            void setColor(const Color &color);
            void setOrigin(const Math::Point3D &origin);

            // Methods
            void display(void);
            RayTracer::Math::Vector3D calculateDirection(RayTracer::Math::Point3D hitPoint) const;
            double getDistance(RayTracer::Math::Point3D hitPoint) const;
            bool hasPosition() const;

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);

        private:
            Math::Point3D _origin;
            Color _color;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const PointLight &light);
};
