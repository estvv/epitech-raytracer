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

    std::cout << "P3" << std::endl << cam.resolution().x() << " " << cam.resolution().y() << std::endl << "255" << std::endl;

    for (double y = 0; y < cam.resolution().y(); y++) {
        for (double x = 0; x < cam.resolution().x(); x++) {
            double u = x / (cam.resolution().x() - 1);
            double v = y / (cam.resolution().y() - 1);
            RayTracer::Ray r = cam.ray(v, u);

            for (auto &prim : scene.getObjects()) {
                if (prim->hits(r)) {
                    write_color(RayTracer::Color(255, 0, 0));
                } else {
                    write_color(RayTracer::Color(0, 0, 128));
                }
            }
        }
    }
}
