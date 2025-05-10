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
    std::shared_ptr<Camera> cam = scene->getCamera();
    std::vector<std::shared_ptr<Light>> lights = scene->getLights();
    std::vector<std::shared_ptr<Primitive>> primitives = scene->getPrimitives();
    double width = cam->getResolution().getX();
    double height = cam->getResolution().getY();
    int old = 0;

    Logger::debug("Rendering [" + Logger::coloring("0%", MY_ORANGE) + "]");
    ofs << "P3" << std::endl << width << " " << height << std::endl << "255" << std::endl;

    for (double y = 0; y < height; y++) {
        for (double x = 0; x < width; x++) {
            Ray ray = cam->ray(x / width,  y / height);
            std::shared_ptr<IPrimitives> closestPrim = nullptr;
            double closestDistance = INFINITY;

            for (auto &primitive : primitives) {
                if (!primitive)
                    continue;

                double hitDistance = primitive->getPrimitive()->getHitDistance(ray);

                if (hitDistance < closestDistance) {
                    closestDistance = hitDistance;
                    closestPrim = primitive->getPrimitive();
                }
            }

            if (closestPrim) {
                Color finalColor(0, 0, 0);
                Color baseColor = closestPrim->getColor();
                Math::Point3D hitPoint = ray.getOrigin() + ray.getDirection() * closestDistance;
                Math::Vector3D normal = closestPrim->normalAt(hitPoint).normalized();
                RayTracer::Math::Vector3D viewDir = (cam->getOrigin() - hitPoint).normalized();

                for (auto &light : lights) {
                    if (!light)
                        continue;

                    // Math::Vector3D lightDir = (light->getLight()->getOrigin() - hitPoint).normalized();
                    // Math::Vector3D lightDir = Math::Vector3D(0, 0, 1).normalized();
                    Math::Vector3D lightDir = light->getLight()->calculateDirection(hitPoint).normalized();
                    Ray lightRay(hitPoint + normal * EPSILON, lightDir);
                    bool inShadow = false;

                    for (auto &primitive : scene->getPrimitives()) {
                        if (!primitive)
                            continue;

                        if (primitive->getPrimitive() != closestPrim && primitive->getPrimitive()->getHitDistance(lightRay) < INFINITY) {
                            inShadow = true;
                            break;
                        }
                    }

                    ModelInfos infos = ModelInfos(hitPoint, normal, viewDir, lightDir, baseColor, scene->getAmbient(), inShadow);
                    std::shared_ptr<Material> material = scene->getMaterials().at(closestPrim->getMaterial());

                    finalColor += material->shade(infos);
                }

                write_color(ofs, (finalColor * scene->getAmbient()));
            } else {
                double a = 0.5 * (y / height + 1);

                write_color(ofs, (Color(1, 1, 1) * (1 - a) + Color(0.5, 0.7, 1) * a) * 255);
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
