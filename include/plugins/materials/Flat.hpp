/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Flat
*/

#pragma once

// Libraries
#include <memory>

// Headers
#include "IMaterials.hpp"
#include "Color.hpp"
#include "AttributesManager.hpp"
#include "Logger.hpp"

namespace RayTracer
{
    class Flat : public virtual IMaterials
    {
        public:
            // Constructors
            Flat();
            Flat(const Color &color);
            Flat(const Flat &flat);
            Flat(Flat &&flat);

            // Destructors
            ~Flat();

            // Operators
            Flat &operator=(const Flat &flat);
            Flat &operator=(Flat &&flat);

            bool operator==(const Flat &flat) const;
            bool operator!=(const Flat &flat) const;

            // Getters
            Color getColor(void) const;
            double getReflectivity(void) const;
            double getRefractivity(void) const;
            double getFuzz(void) const;

            // Setters
            void setColor(const Color &color);

            // Methods
            void display(void);

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);

        private:
            Color _color;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Flat &flat);
};
