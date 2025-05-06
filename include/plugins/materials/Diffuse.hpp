/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Diffuse
*/

#pragma once

// Libraries
#include <memory>

// Headers
#include "IMaterials.hpp"
#include "Color.hpp"
#include "AttributesManager.hpp"
#include "Object.hpp"
#include "Logger.hpp"

namespace RayTracer
{
    class Diffuse : public virtual IMaterials
    {
        public:
            // Constructors
            Diffuse();
            Diffuse(const Color &color);
            Diffuse(const Diffuse &diffuse);
            Diffuse(Diffuse &&diffuse);

            // Destructors
            ~Diffuse();

            // Operators
            Diffuse &operator=(const Diffuse &diffuse);
            Diffuse &operator=(Diffuse &&diffuse);

            bool operator==(const Diffuse &diffuse) const;
            bool operator!=(const Diffuse &diffuse) const;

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
    std::ostream &operator<<(std::ostream &os, const Diffuse &flat);
};
