/*
** EPITECH PROJECT, 2024
** B-OOP-400-LYN-4-1-raytracer-esteve.bascunana
** File description:
** ChessBoardTexture.cpp
*/

// Libraries
#include <memory>
#include <string>
#include <functional>

// Headers
#include "Logger.hpp"
#include "ChessBoardTexture.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const ChessBoardTexture &texture)
{
    return os << "(ChessBoardTexture: (a: " << texture.getA() << "), (b: " << texture.getB() << "))";
}

// Constructors
RayTracer::ChessBoardTexture::ChessBoardTexture()
{
    this->_a = Color(0, 0, 0);
    this->_b = Color(0, 0, 0);
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::ChessBoardTexture::ChessBoardTexture(Color a, Color b)
{
    this->_a = a;
    this->_b = b;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

// Getters
RayTracer::Color RayTracer::ChessBoardTexture::getColorPatternAt(const Math::Point3D &point) const
{
    int x = static_cast<int>(std::floor(point.getX()));
    int y = static_cast<int>(std::floor(point.getY()));
    int z = static_cast<int>(std::floor(point.getZ()));

    if ((x + y + z) % 2 == 0)
        return this->_a;
    else
        return this->_b;
}

RayTracer::Color RayTracer::ChessBoardTexture::getColorAtUV(double u, double v) const
{
    int checkU = static_cast<int>(std::floor(u * 10));
    int checkV = static_cast<int>(std::floor(v * 10));

    if ((checkU + checkV) % 2 == 0)
        return this->_a;
    else
        return this->_b;
}


RayTracer::Color RayTracer::ChessBoardTexture::getA(void) const
{
    return this->_a;
}

RayTracer::Color RayTracer::ChessBoardTexture::getB(void) const
{
    return this->_b;
}

// Setters
void RayTracer::ChessBoardTexture::setA(Color a)
{
    this->_a = a;
}

void RayTracer::ChessBoardTexture::setB(Color b)
{
    this->_b = b;
}

// Methods
void RayTracer::ChessBoardTexture::display(void) const
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

//  Attributes
void RayTracer::ChessBoardTexture::initAttributes(void)
{
    this->_setter.registerAttribute("colorA", [&](Parsing::Object value) {this->setA(static_cast<Color>(value));});
    this->_setter.registerAttribute("colorB", [&](Parsing::Object value) {this->setB(static_cast<Color>(value));});
}

bool RayTracer::ChessBoardTexture::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}