/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** TextureBuilder
*/

#include "TextureBuilder.hpp"

// Methods
RayTracer::TextureBuilder &RayTracer::TextureBuilder::addColorA(Color a)
{
    this->_a = a;
    return *this;
}

RayTracer::TextureBuilder &RayTracer::TextureBuilder::addColorB(Color b)
{
    this->_b = b;
    return *this;
}

// Builder
std::shared_ptr<RayTracer::Texture> RayTracer::TextureBuilder::build(void)
{
    return std::make_shared<ChessBoardTexture>(this->_a, this->_b);
}
