/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rendering
*/

#include "Render.hpp"
#include "Sphere.hpp"
#include "Cylinder.hpp"
#include "Color.hpp"
#include <iostream>
#include <fstream>

// Constructors
RayTracer::Rendering::Rendering()
{
}

// Destructors
RayTracer::Rendering::~Rendering()
{
}

void write_color(std::ofstream &ofs, RayTracer::Color color)
{
    color.clamp();
    int r = static_cast<int>(color.getRed());
    int g = static_cast<int>(color.getGreen());
    int b = static_cast<int>(color.getBlue());

    ofs << r << " " << g << " " << b << std::endl;
}

void RayTracer::Rendering::render(std::shared_ptr<Scene> scene, const std::string &filepath)
{
    std::ofstream ofs(filepath);
    std::shared_ptr<RayTracer::Camera> cam = scene->getCamera();
    std::vector<std::shared_ptr<RayTracer::ILights>> lights = scene->getLights();
    std::shared_ptr<RayTracer::IPrimitives> closestObject = nullptr;
    double closestDistance = INFINITY;
    RayTracer::Ray ray;
    double u = 0;
    double v = 0;

    ofs << "P3" << std::endl << cam->resolution().getX() << " " << cam->resolution().getY() << std::endl << "255" << std::endl;

    for (double y = 0; y < cam->resolution().getY(); y++) {
        for (double x = 0; x < cam->resolution().getX(); x++) {
            u = x / cam->resolution().getX();
            v = y / cam->resolution().getY();
            ray = cam->ray(v, u);
            closestObject = nullptr;
            closestDistance = INFINITY;

            // Récupère l'objet le plus proche et sa distance
            for (auto &prim : scene->getObjects()) {
                if (prim->getHitDistance(ray) < closestDistance) {
                    closestDistance = prim->getHitDistance(ray);
                    closestObject = prim;
                }
            }

            if (closestObject) {
                // Calcul du point hit
                RayTracer::Math::Point3D hitPoint = ray.getOrigin() + ray.getDirection() * closestDistance;
                // Création d'un vecteur normal (perpendiculaire à l'objet) par rapport à ce point
                // Il va servir pour le calcul de la formule de Lambert et pour le rayon de lumière
                RayTracer::Math::Vector3D normal = closestObject->normalAt(hitPoint);
                // Init de la couleur de ce pixel -> il va changer en fonction des lumières touchées etc
                RayTracer::Color finalColor(0, 0, 0);

                for (auto &light : lights) {
                    // Création d'un rayon de lumière se basant sur son origin et l'hitpoint
                    RayTracer::Math::Vector3D lightDir = (light->getOrigin() - hitPoint).normalized();
                    RayTracer::Ray lightRay(hitPoint + normal * EPSILON, lightDir);

                    // Cas où l'objet est en shadow
                    bool inShadow = false;
                    for (auto &obj : scene->getObjects()) {
                        // Check si le rayon de la lumière choisie n'est pas déjà en collision avec un autre objet
                        if (obj != closestObject && obj->getHitDistance(lightRay) < INFINITY) {
                            inShadow = true;
                            break;
                        }
                    }

                    if (!inShadow) {
                        double ambient = scene->getAmbient();
                        // Diffuse de Lambert
                        double diffuse = std::max(0.0, normal.dot(lightDir));
                        double intensity = ambient + diffuse;

                        RayTracer::Color color = closestObject->getColor();
                        finalColor += RayTracer::Color(color.getRed() * intensity, color.getGreen() * intensity, color.getBlue() * intensity);
                    }
                }

                write_color(ofs, finalColor);
            } else {
                // Formule pr le ciel
                double a = 0.5 * (v + 1);

                write_color(ofs, (RayTracer::Color(1, 1, 1) * (1 - a) + RayTracer::Color(0.5, 0.7, 1) * a) * 255);
            }
        }
    }
}
