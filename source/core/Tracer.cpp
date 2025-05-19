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
RayTracer::Result RayTracer::Tracer::trace(const std::shared_ptr<IPrimitives> &hitPrim, const Ray &ray, int depth) const
{
    if (depth >= this->_scene->getDepth())
        return Result(this->_scene->getBackgroundColor(), std::make_shared<Hit>(), false);

    double closestDistance = INFINITY;
    std::shared_ptr<IPrimitives> closestPrim = nullptr;
    std::shared_ptr<Camera> cam = this->_scene->getCamera();
    std::vector<std::shared_ptr<Light>> lights = this->_scene->getLights();
    std::vector<std::shared_ptr<Primitive>> primitives = this->_scene->getPrimitives();
    std::map<std::string, std::shared_ptr<Material>> materials = this->_scene->getMaterials();
    std::map<std::string, std::shared_ptr<Texture>> textures = this->_scene->getTextures();
    std::shared_ptr<Material> closestMaterial = nullptr;
    std::shared_ptr<Texture> closestTexture = nullptr;

    for (auto &primitive : primitives) {
        if (!primitive)
            continue;

        std::shared_ptr<IPrimitives> prim = primitive->getPrimitive();
        double hitDistance = prim->getHitDistance(ray);

        if (prim.get() != hitPrim.get() && hitDistance > EPSILON && hitDistance < closestDistance) {
            closestDistance = hitDistance;
            closestPrim = prim;
        }
    }

    if (!closestPrim)
        return Result(this->_scene->getBackgroundColor(), std::make_shared<Hit>(), false);

    Color finalColor(0, 0, 0);
    Math::Point3D hitPoint = ray.getOrigin() + ray.getDirection() * closestDistance;
    Math::Vector3D normal = closestPrim->normalAt(hitPoint).normalized();
    RayTracer::Math::Vector3D viewDir = (cam->getOrigin() - hitPoint).normalized();

    try {
        closestMaterial = materials.at(closestPrim->getMaterial());
    } catch (const std::out_of_range &e) {
        throw RayTracer::Errors::ConfigError("Material not found: " + closestPrim->getMaterial());
    }
    Hit hit(closestDistance, hitPoint, normal, closestPrim, closestMaterial);

    for (auto &light : lights) {
        if (!light)
        continue;

        auto lightObj = light->getLight();
        Math::Vector3D lightDir = lightObj->calculateDirection(hitPoint).normalized();
        Ray lightRay(hitPoint + normal * EPSILON, lightDir);
        bool inShadow = false;
        double lightDistance = INFINITY;

        if (lightObj->hasPosition())
        lightDistance = lightObj->getDistance(hitPoint);
        for (auto &primitive : primitives) {
            if (!primitive)
                continue;

            auto prim = primitive->getPrimitive();
            if (prim == closestPrim)
                continue;

            double hitDist = prim->getHitDistance(lightRay);

            if (lightObj->hasPosition()) {
                //for pointLights
                if (hitDist > EPSILON && hitDist < lightDistance) {
                    inShadow = true;
                    break;
                }
            } else {
                //for directional
                if (hitDist < INFINITY) {
                    inShadow = true;
                    break;
                }
            }
        }

        Color primColor;
        if (closestPrim->getTexture() == "NONE") {
            primColor = closestPrim->getColor();
        } else {
            auto [u, v] = closestPrim->getUV(hitPoint);
            primColor = textures[closestPrim->getTexture()]->getColorAtUV(u, v);
        }

        Shading shading(hitPoint, normal, viewDir, lightDir, light->getLight()->getColor(), primColor, this->_scene->getAmbient(), this->_scene->getDepth(), inShadow, closestPrim);

        if (closestMaterial->getTransparency() > 0) {
            Ray transparentRay(hitPoint + normal * EPSILON, ray.getDirection());

            Result behind = this->trace(closestPrim, transparentRay, depth + 1);

            if (behind.isHit())
                finalColor += finalColor * (1 - closestMaterial->getTransparency()) + behind.getColor() * closestMaterial->getTransparency();
            else
                finalColor += this->getSkyColor(transparentRay);
        }

        finalColor += closestMaterial->applyModels(shading, std::make_shared<Hit>(hit), *this, depth);
        if (closestPrim->getTexture() != "NONE") {
            finalColor = Color(
                std::min(1.0, finalColor.getRed()),
                std::min(1.0, finalColor.getGreen()),
                std::min(1.0, finalColor.getBlue())
            );
        }
    }

    if (closestPrim->getTexture() != "NONE") {
        Color scaledColor = Color(
            std::clamp(finalColor.getRed() * 255.0, 0.0, 255.0),
            std::clamp(finalColor.getGreen() * 255.0, 0.0, 255.0),
            std::clamp(finalColor.getBlue() * 255.0, 0.0, 255.0)
        );
        return Result(scaledColor, std::make_shared<Hit>(hit), true);
    } else
        return Result(finalColor, std::make_shared<Hit>(hit), true);
}

RayTracer::Color RayTracer::Tracer::getSkyColor(const Ray &ray) const
{
    double t = 0.5 * (ray.getDirection().getY() + 1);

    return (Color(1, 1, 1) * (1 - t) + Color(0.5, 0.7, 1) * t) * 255;
}

double RayTracer::Tracer::computeAmbientOcclusion(const Math::Point3D &hitPoint, const Math::Vector3D &normal, const std::shared_ptr<IPrimitives> &selfPrim) const
{
    double falloffStrength = this->_scene->getAmbientOcclusion(); //the higher it is, the sharper the falloff
    double nRays = this->_scene->getShadingDetail();
    double occlusion = 0.0;

    if (falloffStrength <= 0.0 || nRays <= 0)
        return 1.0;

    for (int i = 0; i < nRays; i++) {
        Math::Vector3D dir = dir.randomHemisphereDirection(normal);
        Ray aoRay(hitPoint + normal * EPSILON, dir);
        double minDist = 1.0;
        bool didHit = false;

        for (const auto &primitive : this->_scene->getPrimitives()) {
            if (!primitive)
                continue;

            auto prim = primitive->getPrimitive();
            if (prim == selfPrim)
                continue;

            double dist = prim->getHitDistance(aoRay);
            if (dist >= EPSILON && dist < minDist) {
                minDist = dist;
                didHit = true;
            }
        }

        if (didHit)
            occlusion += std::exp(-minDist * falloffStrength);
    }

    return 1.0 - (occlusion / nRays);
}

RayTracer::Color RayTracer::Tracer::computeColorBleed(const Math::Point3D &hitPoint, const Math::Vector3D &normal, const std::shared_ptr<IPrimitives> &selfPrim) const
{
    double colorBleedStrength = this->_scene->getColorBleedStrength();
    double nRays = this->_scene->getShadingDetail();
    double falloffStrength = 1.0;
    RayTracer::Color accumulatedColor(0, 0, 0);

    if (falloffStrength <= 0.0 || colorBleedStrength <= 0.0 || nRays <= 0)
        return RayTracer::Color(0, 0, 0);

    for (int i = 0; i < nRays; i++) {
        Math::Vector3D dir = dir.randomHemisphereDirection(normal);
        Ray bleedRay(hitPoint + normal * EPSILON, dir);
        double minDist = std::numeric_limits<double>::max();
        std::shared_ptr<IPrimitives> closestPrim = nullptr;

        for (const auto &primitive : this->_scene->getPrimitives()) {
            if (!primitive)
                continue;

            auto prim = primitive->getPrimitive();
            if (prim == selfPrim)
                continue;

            double dist = prim->getHitDistance(bleedRay);
            if (dist >= EPSILON && dist < minDist) {
                minDist = dist;
                closestPrim = prim;
            }
        }

        if (closestPrim) {
            RayTracer::Color surfaceColor = closestPrim->getColor();
            double weight = std::exp(-minDist * falloffStrength);
            accumulatedColor += surfaceColor * weight;
        }
    }

    return (accumulatedColor / nRays) * colorBleedStrength;
}
