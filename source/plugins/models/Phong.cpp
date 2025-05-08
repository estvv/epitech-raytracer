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

// std::ostream &RayTracer::Models::operator<<(std::ostream &os, const Models::Phong &phong)
// {
//     return os << "(Phong: (SpecularStrength: " << phong.getSpecularStrength() << "), (ShineFocus: " << phong.getShineFocus() << "))";
// }

// Constructors
RayTracer::Models::Phong::Phong()
{
    // this->_specularStrength = 0;
    // this->_shineFocus = 0;
    // Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
    this->initAttributes();
}

// RayTracer::Models::Phong::Phong(double specularStrength, double shineFocus)
// {
//     this->_specularStrength = specularStrength;
//     this->_shineFocus = shineFocus;
//     Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
// }

// Destructors
RayTracer::Models::Phong::~Phong()
{
}

// Getters
double RayTracer::Models::Phong::getSpecularStrength(void) const
{
    return this->_specularStrength;
}

double RayTracer::Models::Phong::getShineFocus(void) const
{
    return this->_shineFocus;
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

void RayTracer::Models::Phong::setShineFocus(double shineFocus)
{
    this->_shineFocus = shineFocus;
}

// Methods
void RayTracer::Models::Phong::display(void) const
{
    std::cout << "oui super" << std::endl;

    // Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

RayTracer::Color RayTracer::Models::Phong::compute(const ModelInfos &infos) const
{
    RayTracer::Math::Vector3D normal = infos.getNormal();
    RayTracer::Math::Vector3D lightDir = infos.getLightDir();
    RayTracer::Math::Vector3D reflectDir = (normal * (2.0 * normal.dot(lightDir)) - lightDir).normalized();
    double spec = std::pow(std::max(0.0, reflectDir.dot(infos.getViewDir())), this->_shineFocus);
    RayTracer::Color specularColor = RayTracer::Color(255.0, 255.0, 255.0) * (spec * this->_specularStrength);

    return specularColor;
}

// Attributes
void RayTracer::Models::Phong::initAttributes(void)
{
    this->_setter.registerAttribute("specularStrength", [&](Parsing::Object value) {this->setSpecularStrength(static_cast<double>(value));});
    this->_setter.registerAttribute("shineFocus", [&](Parsing::Object value) {this->setShineFocus(static_cast<double>(value));});
}

bool RayTracer::Models::Phong::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
