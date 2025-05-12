/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Image
*/

#include "Image.hpp"

// Constructors
Image::Image(std::string filepath)
{
    this->_ofs = std::ofstream(filepath);
    Logger::debug("Opening " + filepath);
}

// Destructors
Image::~Image()
{
    this->_ofs.close();
}

// Methods
void Image::init(double width, double height)
{
    this->_ofs << "P3" << std::endl << width << " " << height << std::endl << "255" << std::endl;
}

void Image::write(RayTracer::Color color)
{
    color.clamp();
    int r = static_cast<int>(color.getRed());
    int g = static_cast<int>(color.getGreen());
    int b = static_cast<int>(color.getBlue());

    this->_ofs << r << " " << g << " " << b << std::endl;
}
