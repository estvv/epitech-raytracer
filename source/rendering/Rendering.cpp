/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rendering
*/

#include "Rendering.hpp"
#include "Sphere.hpp"
#include "Cylinder.hpp"
#include <iostream>

// Constructors
RayTracer::Rendering::Rendering()
{
}

// Destructors
RayTracer::Rendering::~Rendering()
{
}

void write_color(const RayTracer::Math::Vector3D &color)
{
    int r = static_cast<int>(std::min(255.0, std::max(0.0, color.x() * 255)));
    int g = static_cast<int>(std::min(255.0, std::max(0.0, color.y() * 255)));
    int b = static_cast<int>(std::min(255.0, std::max(0.0, color.z() * 255)));

    std::cout << r << " " << g << " " << b << std::endl;
}

void RayTracer::Rendering::render(Scene scene)
{
    RayTracer::Camera cam;

    std::cout << "P3" << std::endl << cam.resolution().x() << " " << cam.resolution().y() << std::endl << "255" << std::endl;

    for (double j = cam.resolution().y() - 1; j >= 0; --j) {
        for (double i = 0; i < cam.resolution().x(); ++i) {
            double u = i / (cam.resolution().x() - 1);
            double v = j / (cam.resolution().y() - 1);
            RayTracer::Ray r = cam.ray(u, v);

            for (auto &prim : scene.Objects3D()) {
                if (prim->hits(r)) {
                    write_color(RayTracer::Math::Vector3D(1.0, 0.0, 0.0));
                } else {
                    write_color(RayTracer::Math::Vector3D(0.0, 0.0, 1.0));
                }
            }
        }
    }
}
