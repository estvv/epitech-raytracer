/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Directional
*/

// Headers
#include "Directional.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::ILights> createLight(void)
    {
        return std::make_shared<RayTracer::Directional>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const Directional &light)
{
    return os << "(Directional: (Color: " << light.getColor() << "), (Origin: " << light.getOrigin() << "))";
}

// Constructors
RayTracer::Directional::Directional()
{
    this->_origin = Math::Point3D();
    this->_color = Color(255, 255, 255);
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Directional::Directional(Math::Point3D origin, Color color)
{
    this->_origin = origin;
    this->_color = color;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Directional::Directional(const Directional &light)
{
    this->setOrigin(light.getOrigin());
    this->setColor(light.getColor());
}

RayTracer::Directional::Directional(Directional &&light)
{
    this->setOrigin(light.getOrigin());
    this->setColor(light.getColor());
}

// Destructors
RayTracer::Directional::~Directional()
{
}

// Operators
RayTracer::Directional &RayTracer::Directional::operator=(const Directional &light)
{
    this->setOrigin(light.getOrigin());
    this->setColor(light.getColor());
    return *this;
}

RayTracer::Directional &RayTracer::Directional::operator=(Directional &&light)
{
    this->setOrigin(light.getOrigin());
    this->setColor(light.getColor());
    return *this;
}

bool RayTracer::Directional::operator==(const Directional &light)
{
    return this->getOrigin() == light.getOrigin() && this->getColor() == light.getColor();
}

bool RayTracer::Directional::operator!=(const Directional &light)
{
    return this->getOrigin() != light.getOrigin() || this->getColor() != light.getColor();
}

// Getters
RayTracer::Math::Point3D RayTracer::Directional::getOrigin(void) const
{
    return this->_origin;
}

RayTracer::Color RayTracer::Directional::getColor(void) const
{
    return this->_color;
}

// Setters
void RayTracer::Directional::setColor(const Color &color)
{
    this->_color = color;
}

void RayTracer::Directional::setOrigin(const Math::Point3D &origin)
{
    this->_origin = origin;
}

// Methods
void RayTracer::Directional::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

// Attributes
void RayTracer::Directional::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("direction", [&](Parsing::Object value) {this->setOrigin(static_cast<Math::Point3D>(value));});
}

bool RayTracer::Directional::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
