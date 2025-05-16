/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PointLight
*/

// Headers
#include "PointLight.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::ILights> createLight(void)
    {
        return std::make_shared<RayTracer::PointLight>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const PointLight &light)
{
    return os << "(PointLight: (Color: " << light.getColor() << "), (Origin: " << light.getOrigin() << "))";
}

// Constructors
RayTracer::PointLight::PointLight()
{
    this->_origin = Math::Point3D();
    this->_color = Color(255, 255, 255);
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::PointLight::PointLight(Math::Point3D origin, Color color)
{
    this->_origin = origin;
    this->_color = color;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::PointLight::PointLight(const PointLight &light)
{
    this->setOrigin(light.getOrigin());
    this->setColor(light.getColor());
}

RayTracer::PointLight::PointLight(PointLight &&light)
{
    this->setOrigin(light.getOrigin());
    this->setColor(light.getColor());
}

// Destructors
RayTracer::PointLight::~PointLight()
{
}

// Operators
RayTracer::PointLight &RayTracer::PointLight::operator=(const PointLight &light)
{
    this->setOrigin(light.getOrigin());
    this->setColor(light.getColor());
    return *this;
}

RayTracer::PointLight &RayTracer::PointLight::operator=(PointLight &&light)
{
    this->setOrigin(light.getOrigin());
    this->setColor(light.getColor());
    return *this;
}

bool RayTracer::PointLight::operator==(const PointLight &light)
{
    return this->getOrigin() == light.getOrigin() && this->getColor() == light.getColor();
}

bool RayTracer::PointLight::operator!=(const PointLight &light)
{
    return this->getOrigin() != light.getOrigin() || this->getColor() != light.getColor();
}

// Getters
RayTracer::Math::Point3D RayTracer::PointLight::getOrigin(void) const
{
    return this->_origin;
}

RayTracer::Color RayTracer::PointLight::getColor(void) const
{
    return this->_color;
}

// Setters
void RayTracer::PointLight::setColor(const Color &color)
{
    this->_color = color;
}

void RayTracer::PointLight::setOrigin(const Math::Point3D &origin)
{
    this->_origin = origin;
}

// Methods
void RayTracer::PointLight::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

RayTracer::Math::Vector3D RayTracer::PointLight::calculateDirection(RayTracer::Math::Point3D hitPoint) const
{
    return this->getOrigin() - hitPoint;
}

double RayTracer::PointLight::getDistance(RayTracer::Math::Point3D hitPoint) const
{
    return (this->getOrigin() - hitPoint).length();
}

bool RayTracer::PointLight::hasPosition() const
{
    return true;
}

// Attributes
void RayTracer::PointLight::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setOrigin(static_cast<Math::Point3D>(value));});
}

bool RayTracer::PointLight::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
