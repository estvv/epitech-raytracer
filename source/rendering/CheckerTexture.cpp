/*
** EPITECH PROJECT, 2024
** B-OOP-400-LYN-4-1-raytracer-esteve.bascunana
** File description:
** CheckerTexture.cpp
*/

// Libraries
#include <memory>
#include <string>
#include <functional>

// Headers
#include "Logger.hpp"
#include "CheckerTexture.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const CheckerTexture &texture)
{
    return os << "(CheckerTexture: (a: " << texture.getA() << "), (b: " << texture.getB() << "))";
}

// Constructors
RayTracer::CheckerTexture::CheckerTexture()
{
    this->_a = Color(0, 0, 0);
    this->_b = Color(0, 0, 0);
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::CheckerTexture::CheckerTexture(Color a, Color b)
{
    this->_a = a;
    this->_b = b;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

// Getters
RayTracer::Color RayTracer::CheckerTexture::getColorPatternAt(const Math::Point3D &point) const
{
    int x = static_cast<int>(std::floor(point.getX()));
    int y = static_cast<int>(std::floor(point.getY()));
    int z = static_cast<int>(std::floor(point.getZ()));

    if ((x + y + z) % 2 == 0)
        return this->_a;
    else
        return this->_b;
}

RayTracer::Color RayTracer::CheckerTexture::getColorAtUV(double u, double v) const
{
    int checkU = static_cast<int>(std::floor(u * 10));
    int checkV = static_cast<int>(std::floor(v * 10));

    if ((checkU + checkV) % 2 == 0)
        return this->_a;
    else
        return this->_b;
}


RayTracer::Color RayTracer::CheckerTexture::getA(void) const
{
    return this->_a;
}

RayTracer::Color RayTracer::CheckerTexture::getB(void) const
{
    return this->_b;
}

// Setters
void RayTracer::CheckerTexture::setA(Color a)
{
    this->_a = a;
}

void RayTracer::CheckerTexture::setB(Color b)
{
    this->_b = b;
}

// Methods
void RayTracer::CheckerTexture::display(void) const
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

//  Attributes
void RayTracer::CheckerTexture::initAttributes(void)
{
    this->_setter.registerAttribute("colorA", [&](Parsing::Object value) {this->setA(static_cast<Color>(value));});
    this->_setter.registerAttribute("colorB", [&](Parsing::Object value) {this->setB(static_cast<Color>(value));});
}

bool RayTracer::CheckerTexture::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}