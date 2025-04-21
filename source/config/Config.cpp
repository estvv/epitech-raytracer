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
const libconfig::Setting &RayTracer::Config::get(const std::string &path) const
{
    if (!this->_cfg.exists(path))
        throw Errors("Config path not found: " + path);
    return this->_cfg.lookup(path);
}

libconfig::Setting &RayTracer::Config::get(const std::string &path)
{
    if (!this->_cfg.exists(path))
        throw Errors("Config path not found: " + path);
    return this->_cfg.lookup(path);
}
