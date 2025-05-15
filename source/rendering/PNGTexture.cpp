/*
** EPITECH PROJECT, 2024
** B-OOP-400-LYN-4-1-raytracer-esteve.bascunana
** File description:
** PNGTexture.cpp
*/

// Libraries
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <memory>
#include <string>
#include <functional>

// Headers
#include "Logger.hpp"
#include "PNGTexture.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const PNGTexture &texture)
{
    return os << "(PNGTexture: (Filepath: " << texture.getFilepath() << "))";
}

// Constructors
RayTracer::PNGTexture::PNGTexture()
{
    this->_filepath = "";
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::PNGTexture::PNGTexture(std::string filePath)
{
    this->_filepath = filePath;
    int w;
    int h;
    int channels;
    unsigned char *data = stbi_load(this->_filepath.c_str(), &w, &h, &channels, 4);
    
    if (!data) {
        Logger::info("TEXTURE:\t" + Logger::coloring("failed to load IMG PATH " + filePath, MY_BLUE));
    }
    this->_pixels.assign(data, data + (w * h * 4));
    this->_chanel = 4;
    this->_width = w;
    this->_height = h;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
    //stbi_image_free(data);
}

RayTracer::PNGTexture::~PNGTexture()
{
    this->_pixels.clear();
}

// Getters
RayTracer::Color RayTracer::PNGTexture::getColorAtUV(double u, double v) const
{
    if (this->_pixels.empty() || this->_width == 0 || this->_height == 0) {
        Logger::error("HEREEREER\n");
        return {255, 0, 255}; // magenta error color
    }

    u = std::fmod(u, 1.0);
    if (u < 0) u += 1.0;

    v = std::fmod(v, 1.0);
    if (v < 0) v += 1.0;
    v = 1.0 - v; // flip vertical axis

    if (u < 0 || u > 1 || v < 0 || v > 1)
        return Color(255, 0, 255); // magenta error color

    double x = static_cast<int>(u * (this->_width - 1));
    double y = static_cast<int>(v * (this->_height - 1));

    // Clamp to avoid out-of-bounds index
    x = std::min(x, this->_width - 1);
    y = std::min(y, this->_height - 1);

    int index = (y * this->_width + x) * this->_chanel;

    if (index + 3 >= static_cast<int>(this->_pixels.size())) {
        Logger::error("HEREEREER\n");
        return {0, 255, 255}; // cyan error color
    }

    double r = this->_pixels[index];
    double g = this->_pixels[index + 1];
    double b = this->_pixels[index + 2];
    double a = this->_chanel >= 4 ? this->_pixels[index + 3] : 255;

    // Alpha blending against white background (255)
    double bg_r = 255.0, bg_g = 255.0, bg_b = 255.0;

    double r2 = r * (a / 255.0) + bg_r * (1.0 - a / 255.0);
    double g2 = g * (a / 255.0) + bg_g * (1.0 - a / 255.0);
    double b2 = b * (a / 255.0) + bg_b * (1.0 - a / 255.0);


    return {r2 / 255, g2 / 255, b2 / 255};
}


std::string RayTracer::PNGTexture::getFilepath(void) const
{
    return this->_filepath;
}

// Setters
void RayTracer::PNGTexture::setFilepath(std::string filePath)
{
    this->_filepath = filePath;
    int w;
    int h;
    int channels;
    unsigned char *data = stbi_load(this->_filepath.c_str(), &w, &h, &channels, 4);
    
    if (!data) {
        Logger::error("TEXTURE:\t" + Logger::coloring("failed to load IMG PATH", MY_BLUE));
        Logger::error("STBI failure reason: " + std::string(stbi_failure_reason()));
        return;
    } else {
        this->_pixels.assign(data, data + (w * h * 4));
        this->_width = w;
        this->_height = h;
        this->_chanel = 4;
        Logger::info("Loaded texture size: " + toString(this->_pixels.size()));
        //stbi_image_free(data);
    }
}

void RayTracer::PNGTexture::setType(std::string type)
{
    this->_type = type;
}

// Methods
void RayTracer::PNGTexture::display(void) const
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

//  Attributes
void RayTracer::PNGTexture::initAttributes(void)
{
    this->_setter.registerAttribute("filepath", [&](Parsing::Object value) {this->setFilepath(static_cast<std::string>(value));});
    this->_setter.registerAttribute("type", [&](Parsing::Object value) {this->setType(static_cast<std::string>(value));});
}

bool RayTracer::PNGTexture::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
