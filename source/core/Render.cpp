/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rendering
*/

// Headers
#include "Render.hpp"

// Constructors
RayTracer::Rendering::Rendering()
{
}

// Destructors
RayTracer::Rendering::~Rendering()
{
}

void RayTracer::Rendering::write_color(std::ofstream &ofs, RayTracer::Color color)
{
    color.clamp();
    int r = static_cast<int>(color.getRed());
    int g = static_cast<int>(color.getGreen());
    int b = static_cast<int>(color.getBlue());

    ofs << r << " " << g << " " << b << std::endl;
}

void RayTracer::Rendering::render(const std::shared_ptr<Scene> &scene, const std::string &filepath)
{
    std::ofstream ofs(filepath);
    std::shared_ptr<Camera> cam = scene->getCamera();
    Math::Point2D resolution = cam->getResolution();
    double width = resolution.getX();
    double height = resolution.getY();
    Tracer tracer(scene);
    double old = 0;

    Logger::debug("Rendering [" + Logger::coloring("0%", MY_ORANGE) + "]");
    ofs << "P3" << std::endl << width << " " << height << std::endl << "255" << std::endl;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Ray ray = cam->ray(static_cast<double>(x) / width, static_cast<double>(y) / height);
            Result res = tracer.trace(nullptr, ray, 0);

            if (!res.getHit())
                this->write_color(ofs, tracer.getSkyColor(ray));
            else
                this->write_color(ofs, res.getColor() * scene->getAmbient());

            double percentage = (y + x) * 100 / (cam->getResolution().getY() + cam->getResolution().getX());

            if (percentage - old >= 1) {
                old = percentage;
                Logger::debug("Rendering [" + Logger::coloring(std::to_string((int)percentage) + "%", MY_ORANGE) + "]");
            }
        }
    }
    Logger::debug("Rendering [" + Logger::coloring("100%", MY_ORANGE) + "]");
}
