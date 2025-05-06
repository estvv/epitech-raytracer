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
    std::vector<Light> lights = scene->getLights();
    std::shared_ptr<RayTracer::IPrimitives> closestPrim = nullptr;
    double closestDistance = INFINITY;
    RayTracer::Ray ray;
    double u = 0;
    double v = 0;
    int old = 0;

    Logger::debug("Rendering [" + Logger::coloring("0%", MY_ORANGE) + "]");
    ofs << "P3" << std::endl << cam->getResolution().getX() << " " << cam->getResolution().getY() << std::endl << "255" << std::endl;

    for (double y = 0; y < cam->getResolution().getY(); y++) {
        for (double x = 0; x < cam->getResolution().getX(); x++) {
            u = x / cam->getResolution().getX();
            v = y / cam->getResolution().getY();
            ray = cam->ray(u, v);
            closestPrim = nullptr;
            closestDistance = INFINITY;

            // Récupère l'objet le plus proche et sa distance
            for (auto &primitive : scene->getPrimitives()) {
                if (!primitive)
                    continue;

                double hitDistance = primitive.getPrimitive()->getHitDistance(ray);

                if (hitDistance < closestDistance) {
                    closestDistance = hitDistance;
                    closestPrim = primitive.getPrimitive();
                }
            }

            if (closestPrim) {
                RayTracer::Color finalColor(0, 0, 0);

                if (closestPrim->getMaterial() == "flat") {
                    finalColor = closestPrim->getColor();
                } else if (closestPrim->getMaterial() == "diffuse") {
                    // Calcul du point hit
                    RayTracer::Math::Point3D hitPoint = ray.getOrigin() + ray.getDirection() * closestDistance;
                    // Création d'un vecteur normal (perpendiculaire à l'objet) par rapport à ce point
                    // Il va servir pour le calcul de la formule de Lambert et pour le rayon de lumière
                    RayTracer::Math::Vector3D normal = closestPrim->normalAt(hitPoint);
                    // Init de la couleur de ce pixel -> il va changer en fonction des lumières touchées etc

                    for (auto &light : lights) {
                        if (!light)
                            continue;

                        // Création d'un rayon de lumière se basant sur son origin et l'hitpoint
                        RayTracer::Math::Vector3D lightDir = (light.getLight()->getOrigin() - hitPoint).normalized();
                        RayTracer::Ray lightRay(hitPoint + normal * EPSILON, lightDir);

                        // Cas où l'objet est en shadow
                        bool inShadow = false;
                        for (auto &primitive : scene->getPrimitives()) {
                            if (!primitive)
                                continue;

                            // Check si le rayon de la lumière choisie n'est pas déjà en collision avec un autre objet
                            if (primitive.getPrimitive() != closestPrim && primitive.getPrimitive()->getHitDistance(lightRay) < INFINITY) {
                                inShadow = true;
                                break;
                            }
                        }

                        double ambient = scene->getAmbient();
                        // Diffuse de Lambert
                        double diffuse = std::max(0.0, normal.dot(lightDir));
                        double intensity = ambient + diffuse;

                        RayTracer::Color color = closestPrim->getColor();
                        if (!inShadow) {
                            finalColor = RayTracer::Color(color.getRed() * intensity, color.getGreen() * intensity, color.getBlue() * intensity);
                        } else {
                            finalColor = RayTracer::Color(color.getRed() / intensity, color.getGreen() / intensity, color.getBlue() / intensity);
                        }
                    }
                } else if (closestPrim->getMaterial() == "metal") {
                    RayTracer::Math::Point3D hitPoint = ray.getOrigin() + ray.getDirection() * closestDistance;
                    RayTracer::Math::Vector3D normal = closestPrim->normalAt(hitPoint);

                    RayTracer::Math::Vector3D reflected = ray.getDirection().normalized().reflect(normal).normalized();
                    RayTracer::Ray reflectedRay(hitPoint + normal * EPSILON, reflected);

                    double reflectedDistance = INFINITY;
                    std::shared_ptr<RayTracer::IPrimitives> reflectedPrim = nullptr;

                    for (auto &primitive : scene->getPrimitives()) {
                        if (!primitive)
                            continue;

                        double hitDist = primitive.getPrimitive()->getHitDistance(reflectedRay);
                        if (hitDist < reflectedDistance) {
                            reflectedDistance = hitDist;
                            reflectedPrim = primitive.getPrimitive();
                        }
                    }

                    if (reflectedPrim) {
                        finalColor = reflectedPrim->getColor() * 0.8;
                    } else {
                        double a = 0.5 * (reflected.getY() + 1.0);
                        finalColor = (RayTracer::Color(1, 1, 1) * (1 - a) + RayTracer::Color(0.5, 0.7, 1) * a) * 255;
                    }
                }

                write_color(ofs, finalColor);
            } else {
                // Formule pr le ciel
                double a = 0.5 * (v + 1);

                write_color(ofs, (RayTracer::Color(1, 1, 1) * (1 - a) + RayTracer::Color(0.5, 0.7, 1) * a) * 255);
            }
            double percentage = (y + x) * 100 / (cam->getResolution().getY() + cam->getResolution().getX());

            if (percentage - old >= 1) {
                old = percentage;
                Logger::debug("Rendering [" + Logger::coloring(std::to_string((int)percentage) + "%", MY_ORANGE) + "]");
            }
        }
    }
    Logger::debug("Rendering [" + Logger::coloring("100%", MY_ORANGE) + "]");
}
