/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Root
*/

// Headers
#include "Root.hpp"

// Constructors
RayTracer::Parsing::Root::Root(const std::string &cfgPath, const std::string &includePath)
{
    this->_cfg.setIncludeDir(includePath.c_str());
    this->_cfg.setOption(libconfig::Config::OptionAllowOverrides, true);
    this->_cfg.readFile(cfgPath.c_str());
}

// Methods
void RayTracer::Parsing::Root::load(const std::string &cfgPath, const std::string &includePath)
{
    this->_cfg.setIncludeDir(includePath.c_str());
    this->_cfg.setOption(libconfig::Config::OptionAllowOverrides, true);
    this->_cfg.readFile(cfgPath.c_str());
}

RayTracer::Parsing::Object RayTracer::Parsing::Root::get(const std::string &path)
{
    return Object(this->_cfg.lookup(path.c_str()));
}
