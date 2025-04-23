/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Core
*/

#include "Core.hpp"

// Constructors
RayTracer::Core::Core(const std::string &filepath) : _parser(filepath)
{
}

// Destructors
RayTracer::Core::~Core()
{
}

int RayTracer::Core::process(void)
{
    this->_render.render(this->_parser.createScene());
    return 0;
}
