/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** TexrtureBuilder
*/

#pragma once

// Libraries
#include <memory>

// Headers
#include "ChessBoardTexture.hpp"
#include "Texture.hpp"

namespace RayTracer
{
    class TextureBuilder
    {
        public:
            // Constructors
            TextureBuilder() = default;

            // Destructors
            ~TextureBuilder() = default;

            // Methods
            TextureBuilder &addColorA(Color a);
            TextureBuilder &addColorB(Color b);

            // Builder
            std::shared_ptr<Texture> build(void);

        private:
            Color _a;
            Color _b;
    };
};
