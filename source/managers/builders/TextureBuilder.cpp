/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** TextureBuilder
*/

#include "TextureBuilder.hpp"

// Methods
RayTracer::TextureBuilder &RayTracer::TextureBuilder::addType(std::string type)
{
    this->_type = type;
    return *this;
}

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

RayTracer::TextureBuilder &RayTracer::TextureBuilder::addFilepath(std::string filePath)
{
    this->_filePath = filePath;
    return *this;
}

RayTracer::TextureBuilder &RayTracer::TextureBuilder::addWidth(double width)
{
    this->_width = width;
    return *this;
}

RayTracer::TextureBuilder &RayTracer::TextureBuilder::addHeight(double height)
{
    this->_height = height;
    return *this;
}

// Builder
std::shared_ptr<RayTracer::Texture> RayTracer::TextureBuilder::build(void)
{
    if (this->_type.compare("png") == 0)
        return std::make_shared<PNGTexture>(this->_filePath);
    else
        return std::make_shared<ChessBoardTexture>(this->_a, this->_b, this->_width, this->_height);
}
