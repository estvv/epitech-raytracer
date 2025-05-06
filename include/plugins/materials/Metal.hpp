/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Metal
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
    class Metal : public virtual IMaterials
    {
        public:
            // Constructors
            Metal();
            Metal(const Color &color);
            Metal(const Metal &metal);
            Metal(Metal &&metal);

            // Destructors
            ~Metal();

            // Operators
            Metal &operator=(const Metal &metal);
            Metal &operator=(Metal &&metal);

            bool operator==(const Metal &metal) const;
            bool operator!=(const Metal &metal) const;

            // Getters
            Color getColor(void) const;
            double getReflectivity(void) const;
            double getRefractivity(void) const;
            double getFuzz(void) const;

            // Setters
            void setColor(const Color &color);
            void setFuzz(const double &fuzz);

            // Methods
            void display(void);

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);

        private:
            Color _color;
            double _fuzz;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Metal &metal);
};
