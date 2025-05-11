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
            Directional(Math::Point3D origin, Color color);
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
            Math::Point3D getOrigin(void) const;
            Color getColor(void) const;

            // Setters
            void setColor(const Color &color);
            void setOrigin(const Math::Point3D &origin);

            // Methods
            void display(void);

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);

        private:
            Math::Point3D _origin;
            Color _color;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Directional &light);
};
