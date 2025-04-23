/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Parser
*/

#include "Parser.hpp"

// Constructors
RayTracer::Parser::Parser(const std::string &filepath)
{
    try {
        this->_cfg.readFile(filepath.c_str());
    } catch (const std::exception &e) {
        throw Errors("Error on: " + filepath);
    }
}

// Destructors
RayTracer::Parser::~Parser()
{
}

// Methods
RayTracer::Camera RayTracer::Parser::getCamera(void)
{
    const libconfig::Setting &camera = this->_cfg.lookup("camera");
    const libconfig::Setting &resolution = camera.lookup("resolution");
    const libconfig::Setting &position = camera.lookup("position");
    const libconfig::Setting &rotation = camera.lookup("rotation");

    int width = resolution.lookup("width");
    int height = resolution.lookup("height");

    double x = position.lookup("x");
    double y = position.lookup("y");
    double z = position.lookup("z");

    double rx = rotation.lookup("x");
    double ry = rotation.lookup("y");
    double rz = rotation.lookup("z");

    double fov = camera.lookup("fov");

    return RayTracer::Camera(fov, Math::Point3D(x, y, z), Math::Vector3D(rx, ry, rz), Math::Point2D(width, height));
}


RayTracer::Scene RayTracer::Parser::getScene(void)
{
    RayTracer::Scene scene(this->getCamera());

    return scene;
}
