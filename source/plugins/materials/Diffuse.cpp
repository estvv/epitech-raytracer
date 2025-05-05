/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Diffuse
*/

// Headers
#include "Diffuse.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IMaterials> createMaterial(void)
    {
        return std::make_shared<RayTracer::Diffuse>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Diffuse &diffuse)
{
    return os << "(Diffuse: (Color: " << diffuse.getColor() << "))";
}

// Constructors
RayTracer::Diffuse::Diffuse()
{
    this->_color = Color();
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Diffuse::Diffuse(const Color &color)
{
    this->_color = color;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Diffuse::Diffuse(const Diffuse &Diffuse)
{
    this->setColor(Diffuse.getColor());
}

RayTracer::Diffuse::Diffuse(Diffuse &&Diffuse)
{
    this->setColor(Diffuse.getColor());
}

// Destructors
RayTracer::Diffuse::~Diffuse()
{
}

// Operators
RayTracer::Diffuse &RayTracer::Diffuse::operator=(const Diffuse &Diffuse)
{
    this->setColor(Diffuse.getColor());
    return *this;
}

RayTracer::Diffuse &RayTracer::Diffuse::operator=(Diffuse &&Diffuse)
{
    this->setColor(Diffuse.getColor());
    return *this;
}

bool RayTracer::Diffuse::operator==(const Diffuse &Diffuse) const
{
    return this->getColor() == Diffuse.getColor();
}

bool RayTracer::Diffuse::operator!=(const Diffuse &Diffuse) const
{
    return this->getColor() != Diffuse.getColor();
}

// Getters
RayTracer::Color RayTracer::Diffuse::getColor(void) const
{
    return this->_color;
}

// Setters
void RayTracer::Diffuse::setColor(const Color &color)
{
    this->_color = color;
}

// Attributes
void RayTracer::Diffuse::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
}

bool RayTracer::Diffuse::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
