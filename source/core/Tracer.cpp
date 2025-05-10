/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Tracer
*/

#include "Tracer.hpp"

// Constructors
RayTracer::Tracer::Tracer(const std::shared_ptr<Scene> &scene)
{
    this->_scene = scene;
}

// Destructors
RayTracer::Tracer::~Tracer()
{
}

// Methods
std::pair<RayTracer::Color, bool> RayTracer::Tracer::trace(const Ray &ray, int depth) const
{
    if (depth >= MAX_RECURSION_DEPTH)
        return std::pair(this->_scene->getBackgroundColor(), false);

    std::shared_ptr<Camera> cam = this->_scene->getCamera();
    const auto &lights = this->_scene->getLights();
    const auto &primitives = this->_scene->getPrimitives();
    const auto &materials = this->_scene->getMaterials();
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

    if (!closestPrim)
        return std::pair(this->_scene->getBackgroundColor(), false);

    Color finalColor(0, 0, 0);
    Color baseColor = closestPrim->getColor();
    Math::Point3D hitPoint = ray.getOrigin() + ray.getDirection() * closestDistance;
    Math::Vector3D normal = closestPrim->normalAt(hitPoint).normalized();
    RayTracer::Math::Vector3D viewDir = (cam->getOrigin() - hitPoint).normalized();
    ModelInfos infos(hitPoint, normal, viewDir, {}, baseColor, this->_scene->getAmbient(), false);
    std::shared_ptr<Material> material = materials.at(closestPrim->getMaterial());

    for (auto &light : lights) {
        if (!light)
            continue;

        Math::Vector3D lightDir = (light->getLight()->getOrigin() - hitPoint).normalized();
        Ray lightRay(hitPoint + normal * EPSILON, lightDir);
        bool inShadow = false;

        for (auto &primitive : primitives) {
            if (!primitive)
                continue;
            if (primitive->getPrimitive() != closestPrim &&
                primitive->getPrimitive()->getHitDistance(lightRay) < INFINITY) {
                inShadow = true;
                break;
            }
        }

        infos = ModelInfos(hitPoint, normal, viewDir, lightDir, baseColor, this->_scene->getAmbient(), inShadow);
        finalColor += material->applyModels(infos, *this, depth);
    }
    return std::pair(finalColor, true);
}

RayTracer::Color RayTracer::Tracer::getSkyColor(const Ray &ray) const
{
    double t = 0.5 * (ray.getDirection().getY() + 1);

    return (Color(1, 1, 1) * (1 - t) + Color(0.5, 0.7, 1) * t) * 255;
}
