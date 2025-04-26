/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rendering
*/

#include "Render.hpp"
#include "Sphere.hpp"
#include "Color.hpp"
#include <iostream>

// Constructors
RayTracer::Rendering::Rendering()
{
}

// Destructors
RayTracer::Rendering::~Rendering()
{
}

void write_color(RayTracer::Color color)
{
    color.clamp(0, 255);
    int r = static_cast<int>(color.getRed());
    int g = static_cast<int>(color.getGreen());
    int b = static_cast<int>(color.getBlue());

    std::cout << r << " " << g << " " << b << std::endl;
}

void RayTracer::Rendering::render(Scene scene)
{
    RayTracer::Camera cam = scene.getCamera();
    std::vector<std::shared_ptr<ILights>> lights = scene.getLights();

    std::cout << "P3\n" << cam.resolution().x() << " " << cam.resolution().y() << "\n255\n";

    for (double y = 0; y < cam.resolution().y(); y++) {
        for (double x = 0; x < cam.resolution().x(); x++) {
            double u = x / (cam.resolution().x() - 1);
            double v = y / (cam.resolution().y() - 1);

            RayTracer::Ray r = cam.ray(v, u);
            double t = 0.5 * (v + 1);
            RayTracer::Color skyColor = (RayTracer::Color(1, 1, 1) * (1 - t) + RayTracer::Color(0.5, 0.7, 1) * t) * 255;
            write_color(skyColor);
        }
    }
}
