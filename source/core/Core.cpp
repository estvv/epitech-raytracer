/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Core
*/

#include "Core.hpp"

// Constructors
RayTracer::Core::Core(const std::string &filepath) : _filepath(filepath)
{
}

// Destructors
RayTracer::Core::~Core()
{
}

int RayTracer::Core::process(void)
{
    std::shared_ptr<Scene> scene;

    try {
        RayTracer::Parsing::Parser parser(this->_filepath);

        scene = parser.createScene();
    } catch (const RayTracer::Errors::ParsingError &e) {
        std::cerr << e.what() << std::endl;
        return 84;
    } catch (const RayTracer::Errors::ConfigError &e) {
        std::cerr << e.what() << std::endl;
        return 84;
    }
    this->_render.render(scene);
    return 0;
}
