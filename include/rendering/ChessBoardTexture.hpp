/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ChessBoardTexture
*/

#pragma once

// Libraries
#include <memory>
#include <vector>

// Headers
#include "AttributesManager.hpp"
#include "Texture.hpp"
#include "Color.hpp"
#include "Point3D.hpp"

namespace RayTracer
{
    class ChessBoardTexture : public RayTracer::Texture
    {
        public:
            // Constructors
            ChessBoardTexture();
            ChessBoardTexture(Color a, Color b);

            // Destructors
            ~ChessBoardTexture() = default;

            // Getters
            Color getColorPatternAt(const Math::Point3D &point) const;
            Color getColorAtUV(double u, double v) const;
            Color getA(void) const;
            Color getB(void) const;

            // Setters
            void setA(Color a);
            void setB(Color b);

            // Methods
            void display(void) const;

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);

        private:
            Color _a;
            Color _b;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const ChessBoardTexture &texture);
};
