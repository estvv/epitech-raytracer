/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Phong
*/

#include "Phong.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::Models::IModels> createModel(void)
    {
        return std::make_shared<RayTracer::Models::Phong>();
    }
}

std::ostream &RayTracer::Models::operator<<(std::ostream &os, const Models::Phong &phong)
{
    return os << "(Phong: (SpecularStrength: " << phong.getSpecularStrength() << "), (Shininess: " << phong.getShininess() << "))";
}

// Constructors
RayTracer::Models::Phong::Phong()
{
    this->_specularStrength = 0;
    this->_shininess = 0;
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Models::Phong::Phong(double specularStrength, double shininess)
{
    this->_specularStrength = specularStrength;
    this->_shininess = shininess;
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

// Destructors
RayTracer::Models::Phong::~Phong()
{
}

// Getters
double RayTracer::Models::Phong::getSpecularStrength(void) const
{
    return this->_specularStrength;
}

double RayTracer::Models::Phong::getShininess(void) const
{
    return this->_shininess;
}

std::string RayTracer::Models::Phong::getType(void) const
{
    return "Phong";
}

// Setters
void RayTracer::Models::Phong::setSpecularStrength(double specularStrength)
{
    this->_specularStrength = specularStrength;
}

void RayTracer::Models::Phong::setShininess(double shininess)
{
    this->_shininess = shininess;
}

// Methods
void RayTracer::Models::Phong::display(void) const
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

RayTracer::Color RayTracer::Models::Phong::compute(const ModelInfos &infos) const
{
    infos.getBaseColor();

    return Color();
}

// Attributes
void RayTracer::Models::Phong::initAttributes(void)
{
    this->_setter.registerAttribute("specularStrength", [&](Parsing::Object value) {this->setSpecularStrength(static_cast<double>(value));});
    this->_setter.registerAttribute("shininess", [&](Parsing::Object value) {this->setShininess(static_cast<double>(value));});
}

bool RayTracer::Models::Phong::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
