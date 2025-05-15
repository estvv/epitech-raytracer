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
#include "PNGTexture.hpp"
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
            TextureBuilder &addType(std::string type);
            TextureBuilder &addColorA(Color a);
            TextureBuilder &addColorB(Color b);
            TextureBuilder &addFilepath(std::string filePath);
            TextureBuilder &addWidth(double width);
            TextureBuilder &addHeight(double height);

            // Builder
            std::shared_ptr<Texture> build(void);

        private:
            std::string _type;
            Color _a;
            Color _b;
            std::string _filePath;
            double _width;
            double _height;
    };
};
