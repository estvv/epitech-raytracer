/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Lambert
*/

#include "Lambert.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::Models::IModels> createModel(void)
    {
        return std::make_shared<RayTracer::Models::Lambert>();
    }
}

std::ostream &RayTracer::Models::operator<<(std::ostream &os, const Lambert &lambert)
{
    return os << "(Lambert: " << "(Exposure: " << lambert.getExposure() << "))";
}

// Constructors
RayTracer::Models::Lambert::Lambert()
{
    this->initAttributes();
    this->_exposure = 1;
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

// Destructors
RayTracer::Models::Lambert::~Lambert()
{
}

// Getters
std::string RayTracer::Models::Lambert::getType(void) const
{
    return "Lambert";
}

double RayTracer::Models::Lambert::getExposure(void) const
{
    return this->_exposure;
}

//Setters
void RayTracer::Models::Lambert::setExposure(double exposure)
{
    this->_exposure = exposure;
}

// Methods
RayTracer::Color RayTracer::Models::Lambert::compute(const Shading &infos) const
{
    double dotNL = std::max(0.0, infos.getNormal().dot(infos.getLightDir()));
    double exposure = this->getExposure();
    double diffuse = std::pow(dotNL, 1 / std::max(0.01, exposure));

    if (!infos.isInShadow())
        return (infos.getBaseColor() * diffuse) * (infos.getLightColor() / 255);
    else
        return Color(0, 0, 0);
}

void RayTracer::Models::Lambert::display(void) const
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

// Attributes
void RayTracer::Models::Lambert::initAttributes(void)
{
    this->_setter.registerAttribute("exposure", [&](Parsing::Object value) {this->setExposure(static_cast<double>(value));});
}

bool RayTracer::Models::Lambert::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
