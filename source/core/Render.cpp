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
    std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> lights = scene->getLights();
    std::shared_ptr<RayTracer::IPrimitives> closestPrim = nullptr;
    double closestDistance = INFINITY;
    RayTracer::Ray ray;
    double u = 0;
    double v = 0;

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
            for (auto &[loader, prim] : scene->getObjects()) {
                if (!prim)
                    continue;

                // std::cout << prim->getType() << std::endl;

                double hitDistance = prim->getHitDistance(ray);

                if (hitDistance < closestDistance) {
                    closestDistance = hitDistance;
                    closestPrim = prim;
                }
            }

            if (closestPrim) {
                // Calcul du point hit
                RayTracer::Math::Point3D hitPoint = ray.getOrigin() + ray.getDirection() * closestDistance;
                // Création d'un vecteur normal (perpendiculaire à l'objet) par rapport à ce point
                // Il va servir pour le calcul de la formule de Lambert et pour le rayon de lumière
                RayTracer::Math::Vector3D normal = closestPrim->normalAt(hitPoint).normalized();
                // Init de la couleur de ce pixel -> il va changer en fonction des lumières touchées etc
                RayTracer::Color finalColor(0, 0, 0);

                for (auto &[loader, light] : lights) {
                    if (!light) {
                        continue;
                    }
                    // Création d'un rayon de lumière se basant sur son origin et l'hitpoint
                    RayTracer::Math::Vector3D lightDir = (light->getOrigin() - hitPoint).normalized();
                    RayTracer::Ray lightRay(hitPoint + normal * EPSILON, lightDir);

                    // Cas où l'objet est en shadow
                    bool inShadow = false;
                    for (auto &[loader, prim] : scene->getObjects()) {
                        if (!prim)
                            continue;
                        // Check si le rayon de la lumière choisie n'est pas déjà en collision avec un autre objet
                        if (prim != closestPrim && prim->getHitDistance(lightRay) < INFINITY) {
                            inShadow = true;
                            break;
                        }
                    }

                    if (!inShadow) {
                        double ambient = scene->getAmbient();

                        // Diffuse
                        double dotNL = std::max(0.0, normal.dot(lightDir));
                        double exposure = 0.5;/* closestPrim->getExposure(); */
                        double diffuse = std::pow(dotNL, 1.0 / std::max(0.01, exposure));

                        // Specular
                        double specularIntensity = 0.5; // how white the reflection is
                        double shineFocus = 30.0; // 30.0 or 50.0 is default. the higher the focus the smaller the shininess dot

                        RayTracer::Math::Vector3D viewDir = (cam->getOrigin() - hitPoint).normalized();
                        RayTracer::Math::Vector3D reflectDir = (normal * (2.0 * normal.dot(lightDir)) - lightDir).normalized();
                        double spec = std::pow(std::max(0.0, reflectDir.dot(viewDir)), shineFocus);

                        RayTracer::Color color = closestPrim->getColor();
                        RayTracer::Color ambientColor = color * ambient;
                        RayTracer::Color diffuseColor = color * diffuse;
                        RayTracer::Color specularColor = RayTracer::Color(255.0, 255.0, 255.0) * (spec * specularIntensity);

                        finalColor += ambientColor + diffuseColor + specularColor;
                    }
                }

                write_color(ofs, finalColor);
            } else {
                // Formule pr le ciel
                double a = 0.5 * (v + 1);

                write_color(ofs, (RayTracer::Color(1.0, 1.0, 1.0) * (1.0 - a) + RayTracer::Color(0.5, 0.7, 1.0) * a) * 255.0);
            }
        }
    }
    Logger::debug("Rendering [" + Logger::coloring("100%", MY_ORANGE) + "]");
}
