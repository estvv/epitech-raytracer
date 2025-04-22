/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Core
*/

#include "Core.hpp"

// Constructors
RayTracer::Core::Core()
{
}

// Destructors
RayTracer::Core::~Core()
{
}

void write_color(const math::Vector3D &color)
{
    int r = static_cast<int>(std::min(255.0, std::max(0.0, color.x() * 255)));
    int g = static_cast<int>(std::min(255.0, std::max(0.0, color.y() * 255)));
    int b = static_cast<int>(std::min(255.0, std::max(0.0, color.z() * 255)));

    std::cout << r << " " << g << " " << b << std::endl;
}

int RayTracer::Core::process(const std::string &name)
{
    (void)name;
    // RayTracer::Config cfg(name);

    // std::cout << cfg["camera"] << std::endl;

    const double image_width = 400;
    const double image_height = 400;

    RayTracer::Camera cam;
    RayTracer::Sphere s(math::Point3D(0, 0, -1), 0.5);

    std::cout << "P3" << std::endl << image_width << " " << image_height << std::endl << "255" << std::endl;

    // Besoin de commencer j à hauteur car sinon inversement vertical
    for (double j = image_height - 1; j >= 0; j--) {
        for (double i = 0; i < image_width; i++) {
            RayTracer::Ray r = cam.ray(i / (image_width - 1), j / (image_height - 1));

            if (s.hits(r)) {
                write_color(math::Vector3D(1.0, 0.0, 0.0));
            } else {
                write_color(math::Vector3D(0.0, 0.0, 1.0));
            }
        }
    }
    return 0;
}
