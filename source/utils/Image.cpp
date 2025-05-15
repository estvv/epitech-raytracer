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
    this->_filepath = filepath;
    this->_ofs.open(_filepath);
    Logger::debug("Opening " + this->_filepath);
}

// Destructors
Image::~Image()
{
    this->_ofs.close();
    Logger::debug("Closing " + this->_filepath);
}

// Getters
const std::vector<RayTracer::Color> &Image::getBuffer() const
{
    return this->_buffer;
}

// Methods
void Image::init(double width, double height)
{
    this->_width = width;
    this->_height = height;
    this->_buffer.resize(this->_width * this->_height);
    this->_ofs << "P3" << std::endl << this->_width << " " << this->_height << std::endl << "255" << std::endl;
}

void Image::append(RayTracer::Color color, int x, int y)
{
    this->_buffer[y * this->_width + x] = color;
}

void Image::write(RayTracer::Color color)
{
    int r = static_cast<int>(color.getRed());
    int g = static_cast<int>(color.getGreen());
    int b = static_cast<int>(color.getBlue());

    this->_ofs << r << " " << g << " " << b << std::endl;
}

void Image::save(void)
{
    for (const auto &color : this->_buffer) {
        int r = static_cast<int>(color.getRed());
        int g = static_cast<int>(color.getGreen());
        int b = static_cast<int>(color.getBlue());

        this->_ofs << r << " " << g << " " << b << std::endl;
    }
}
