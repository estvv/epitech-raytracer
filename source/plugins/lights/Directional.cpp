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
    return os << "(Directional: (Color: " << light.getColor() << "), (Direction: " << light.getDirection() << "))";
}

// Constructors
RayTracer::Directional::Directional()
{
    this->_direction = Math::Vector3D(1, 1, 1);
    this->_color = Color(255, 255, 255);
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Directional::Directional(Math::Vector3D direction, Color color)
{
    this->_direction = direction;
    this->_color = color;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Directional::Directional(const Directional &light)
{
    this->setDirection(light.getDirection());
    this->setColor(light.getColor());
}

RayTracer::Directional::Directional(Directional &&light)
{
    this->setDirection(light.getDirection());
    this->setColor(light.getColor());
}

// Destructors
RayTracer::Directional::~Directional()
{
}

// Operators
RayTracer::Directional &RayTracer::Directional::operator=(const Directional &light)
{
    this->setDirection(light.getDirection());
    this->setColor(light.getColor());
    return *this;
}

RayTracer::Directional &RayTracer::Directional::operator=(Directional &&light)
{
    this->setDirection(light.getDirection());
    this->setColor(light.getColor());
    return *this;
}

bool RayTracer::Directional::operator==(const Directional &light)
{
    return this->getDirection() == light.getDirection() && this->getColor() == light.getColor();
}

bool RayTracer::Directional::operator!=(const Directional &light)
{
    return this->getDirection() != light.getDirection() || this->getColor() != light.getColor();
}

// Getters
RayTracer::Math::Vector3D RayTracer::Directional::getDirection(void) const
{
    return this->_direction;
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

void RayTracer::Directional::setDirection(const Math::Vector3D &direction)
{
    this->_direction = direction;
}

// Methods
void RayTracer::Directional::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

RayTracer::Math::Vector3D RayTracer::Directional::calculateDirection(RayTracer::Math::Point3D hitPoint[[maybe_unused]]) const
{
    return this->getDirection();
}

double RayTracer::Directional::getDistance(RayTracer::Math::Point3D hitPoint[[maybe_unused]]) const
{
    return INFINITY;
}

bool RayTracer::Directional::hasPosition() const
{
    return false;
}

// Attributes
void RayTracer::Directional::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("direction", [&](Parsing::Object value) {this->setDirection(static_cast<Math::Vector3D>(value.asVector3D()));});
}

bool RayTracer::Directional::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
