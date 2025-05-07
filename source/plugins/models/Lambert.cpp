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

// std::ostream &RayTracer::Models::operator<<(std::ostream &os, const Lambert &lambert)
// {
//     return os << "(Lambert)";
// }

// Constructors
RayTracer::Models::Lambert::Lambert()
{
    this->initAttributes();
    // Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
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

// Methods
RayTracer::Color RayTracer::Models::Lambert::compute(const ModelInfos &infos) const
{
    double diffuse = std::max(0.0, infos.getNormal().dot(infos.getLightDir()));

    if (!infos.getInShadow())
        return (infos.getBaseColor() * diffuse);
    else
        return (infos.getBaseColor() / diffuse);
}

void RayTracer::Models::Lambert::display(void) const
{
    std::cout << "oui super" << std::endl;
    // Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

// Attributes
void RayTracer::Models::Lambert::initAttributes(void)
{
}

bool RayTracer::Models::Lambert::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
