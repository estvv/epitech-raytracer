/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Directional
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
    class Directional : public virtual ILights
    {
        public:
            // Constructors
            Directional();
            Directional(Math::Vector3D direction, Color color);
            Directional(const Directional &light);
            Directional(Directional &&light);

            // Destructors
            ~Directional();

            // Operators
            Directional &operator=(const Directional &light);
            Directional &operator=(Directional &&light);

            bool operator==(const Directional &light);
            bool operator!=(const Directional &light);

            // Getters
            Math::Vector3D getDirection(void) const;
            Color getColor(void) const;

            // Setters
            void setColor(const Color &color);
            void setDirection(const Math::Vector3D &direction);

            // Methods
            void display(void);
            RayTracer::Math::Vector3D calculateDirection(RayTracer::Math::Point3D hitPoint) const;
            double getDistance(RayTracer::Math::Point3D hitPoint) const;

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);
            bool hasPosition() const;

        private:
            Math::Vector3D _direction;
            Color _color;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Directional &light);
};
