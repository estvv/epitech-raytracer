/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Metal
*/

#include "Metal.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IMaterials> createMaterial(void)
    {
        return std::make_shared<RayTracer::Metal>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Metal &metal)
{
    return os << "(Metal: (Color: " << metal.getColor() << "), (Fuzz: " << metal.getFuzz() << "))";
}

// Constructors
RayTracer::Metal::Metal()
{
    this->_color = Color();
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Metal::Metal(const Color &color)
{
    this->_color = color;
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
    this->initAttributes();
}

RayTracer::Metal::Metal(const Metal &metal)
{
    this->setColor(metal.getColor());
}

RayTracer::Metal::Metal(Metal &&metal)
{
    this->setColor(metal.getColor());
}

// Destructors
RayTracer::Metal::~Metal()
{
}

// Operators
RayTracer::Metal &RayTracer::Metal::operator=(const Metal &metal)
{
    this->setColor(metal.getColor());
    return *this;
}

RayTracer::Metal &RayTracer::Metal::operator=(Metal &&metal)
{
    this->setColor(metal.getColor());
    return *this;
}

bool RayTracer::Metal::operator==(const Metal &metal) const
{
    return this->getColor() == metal.getColor();
}

bool RayTracer::Metal::operator!=(const Metal &metal) const
{
    return this->getColor() != metal.getColor();
}

// Getters
RayTracer::Color RayTracer::Metal::getColor(void) const
{
    return this->_color;
}

double RayTracer::Metal::getReflectivity(void) const
{
    return 0;
}

double RayTracer::Metal::getRefractivity(void) const
{
    return 0;
}

double RayTracer::Metal::getFuzz(void) const
{
    return 0;
}

// Setters
void RayTracer::Metal::setColor(const Color &color)
{
    this->_color = color;
}

void RayTracer::Metal::setFuzz(const double &fuzz)
{
    this->_fuzz = fuzz;
}

// Methods
void RayTracer::Metal::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

// Attributes
void RayTracer::Metal::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("fuzz", [&](Parsing::Object value) {this->setFuzz(static_cast<double>(value));});
}

bool RayTracer::Metal::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
