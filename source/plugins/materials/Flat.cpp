/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Flat
*/

#include "Flat.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IMaterials> createMaterial(void)
    {
        return std::make_shared<RayTracer::Flat>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Flat &flat)
{
    return os << "(Flat: (Color: " << flat.getColor() << "))";
}

// Constructors
RayTracer::Flat::Flat()
{
    this->_color = Color();
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Flat::Flat(const Color &color)
{
    this->_color = color;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Flat::Flat(const Flat &flat)
{
    this->setColor(flat.getColor());
}

RayTracer::Flat::Flat(Flat &&flat)
{
    this->setColor(flat.getColor());
}

// Destructors
RayTracer::Flat::~Flat()
{
}

// Operators
RayTracer::Flat &RayTracer::Flat::operator=(const Flat &flat)
{
    this->setColor(flat.getColor());
    return *this;
}

RayTracer::Flat &RayTracer::Flat::operator=(Flat &&flat)
{
    this->setColor(flat.getColor());
    return *this;
}

bool RayTracer::Flat::operator==(const Flat &flat) const
{
    return this->getColor() == flat.getColor();
}

bool RayTracer::Flat::operator!=(const Flat &flat) const
{
    return this->getColor() != flat.getColor();
}

// Getters
RayTracer::Color RayTracer::Flat::getColor(void) const
{
    return this->_color;
}

double RayTracer::Flat::getReflectivity(void) const
{
    return 0;
}

double RayTracer::Flat::getRefractivity(void) const
{
    return 0;
}

double RayTracer::Flat::getFuzz(void) const
{
    return 0;
}

// Methods
void RayTracer::Flat::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

// Setters
void RayTracer::Flat::setColor(const Color &color)
{
    this->_color = color;
}

// Attributes
void RayTracer::Flat::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
}

bool RayTracer::Flat::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
