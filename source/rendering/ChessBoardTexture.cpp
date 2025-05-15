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
    return os << "(ChessBoardTexture: (a: " << texture.getA() << "), (b: " << texture.getB() << "), (width: " << texture.getWidth() << "), (height: " << texture.getHeight() << "))";
}

// Constructors
RayTracer::ChessBoardTexture::ChessBoardTexture()
{
    this->_a = Color(0, 0, 0);
    this->_b = Color(0, 0, 0);
    this->_width = 10.0;
    this->_height = 10.0;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::ChessBoardTexture::ChessBoardTexture(Color a, Color b, double width, double height)
{
    this->_a = a;
    this->_b = b;
    this->_width = width;
    this->_height = height;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

// Getters
RayTracer::Color RayTracer::ChessBoardTexture::getColorAtUV(double u, double v) const
{
    int checkU = static_cast<int>(std::floor(u * this->_width));
    int checkV = static_cast<int>(std::floor(v * this->_height));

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

double RayTracer::ChessBoardTexture::getWidth(void) const
{
    return this->_width;
}

double RayTracer::ChessBoardTexture::getHeight(void) const
{
    return this->_height;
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

void RayTracer::ChessBoardTexture::setWidth(double width)
{
    this->_width = width;
}

void RayTracer::ChessBoardTexture::setHeight(double height)
{
    this->_height = height;
}

void RayTracer::ChessBoardTexture::setType(std::string type)
{
    this->_type = type;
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
    this->_setter.registerAttribute("width", [&](Parsing::Object value) {this->setWidth(static_cast<double>(value));});
    this->_setter.registerAttribute("height", [&](Parsing::Object value) {this->setHeight(static_cast<double>(value));});
    this->_setter.registerAttribute("type", [&](Parsing::Object value) {this->setType(static_cast<std::string>(value));});
}

bool RayTracer::ChessBoardTexture::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}