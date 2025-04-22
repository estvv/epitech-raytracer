/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Config
*/

// Headers
#include "Config.hpp"

// Constructors
RayTracer::Config::Config(const std::string &filepath)
{
    try {
        this->_cfg.readFile(filepath.c_str());
    } catch (const std::exception &e) {
        throw Errors("Error on: " + filepath);
    }
}

// Methods
libconfig::Setting &RayTracer::Config::operator[](const std::string &key)
{
    return _cfg.lookup(key);
}

const libconfig::Setting &RayTracer::Config::operator[](const std::string &key) const
{
    return _cfg.lookup(key);
}
