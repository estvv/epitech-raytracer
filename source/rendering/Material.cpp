/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Material
*/

// Headers
#include "Material.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const Material &material)
{
    return os << "(Material: (Reflectivity: " << material.getReflectivity() << "), (Fuzz: " << material.getFuzz() << "), (Refractivity: " << material.getRefractivity() << "), (IOR: " << material.getIOR() << "), (Transparency: " << material.getTransparency() << "))";
}

RayTracer::Math::Vector3D randomInUnitSphere(void)
{
    RayTracer::Math::Vector3D p (
        ((double)rand() / RAND_MAX) * 2 - 1,
        ((double)rand() / RAND_MAX) * 2 - 1,
        ((double)rand() / RAND_MAX) * 2 - 1
    );

    while (p.dot(p) >= 1) {
        p = RayTracer::Math::Vector3D(
            ((double)rand() / RAND_MAX) * 2 - 1,
            ((double)rand() / RAND_MAX) * 2 - 1,
            ((double)rand() / RAND_MAX) * 2 - 1
        );
    }
    return p;
};

// Constructors
RayTracer::Material::Material()
{
    this->_reflectivity = 0;
    this->_fuzz = 0;
    this->_refractivity = 0;
    this->_ior = 0;
    this->_transparency = 0;
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Material::Material(const std::vector<std::shared_ptr<Models::Model>> &models, double reflectivity, double fuzz, double refractivity, double ior, double transparency)
{
    this->_models = models;
    this->_reflectivity = reflectivity;
    this->_fuzz = fuzz;
    this->_refractivity = refractivity;
    this->_ior = ior;
    this->_transparency = transparency;
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

// Destructors
RayTracer::Material::~Material()
{
}

// Getters
std::vector<std::shared_ptr<RayTracer::Models::Model>> RayTracer::Material::getModels(void) const
{
    return this->_models;
}

double RayTracer::Material::getReflectivity(void) const
{
    return this->_reflectivity;
}

double RayTracer::Material::getFuzz(void) const
{
    return this->_fuzz;
}

double RayTracer::Material::getRefractivity(void) const
{
    return this->_refractivity;
}

double RayTracer::Material::getIOR(void) const
{
    return this->_ior;
}

double RayTracer::Material::getTransparency(void) const
{
    return this->_transparency;
}

// Methods
RayTracer::Color RayTracer::Material::applyModels(const Shading &shading, const std::shared_ptr<Hit> &hit, const Tracer &tracer, int depth) const
{
    Color result = shading.getBaseColor();

    if (depth >= shading.getDepth()) {
        return result;
    }

    result *= tracer.computeAmbientOcclusion(shading.getHitPoint(), shading.getNormal(), shading.getSelfPrim());

    for (auto &model : this->_models)
        result += model->getModel()->compute(shading);

    if (this->_reflectivity > 0)
        result = applyReflectivity(shading, hit, tracer, result, depth);

    if (this->_refractivity > 0)
        result = applyRefractivity(shading, hit, tracer, result, depth);

    if (this->_transparency > 0)
        result = applyTransparency(shading, hit, tracer, result, depth);

    result += tracer.computeColorBleed(shading.getHitPoint(), shading.getNormal(), shading.getSelfPrim());
    return result;
}

RayTracer::Color RayTracer::Material::applyReflectivity(const Shading &shading, const std::shared_ptr<Hit> &hit, const Tracer &tracer, const Color &color, int depth) const
{
    if (depth >= shading.getDepth())
        return color;

    // R = N * 2(N.V) - V
    // N = normal
    // V = direction de la caméra
    // R = vecteur réfléchie
    Math::Vector3D N = hit->getNormal().normalized();
    Math::Vector3D V = shading.getViewDir().normalized();
    Math::Vector3D R = (N * (2 * N.dot(V)) - V).normalized();

    if (this->_fuzz > 0)
        R = (R + randomInUnitSphere() * this->_fuzz).normalized();

    Ray reflectedRay(shading.getHitPoint() + N * EPSILON, R);
    Result res = tracer.trace(hit->getPrimitive(), reflectedRay, depth + 1);
    Color rc;

    if (res.isHit()) {
        const std::shared_ptr<Hit> &newHit = res.getHit();
        Shading newShade(
            newHit->getPoint(),
            newHit->getNormal(),
            shading.getViewDir(),
            shading.getLightDir(),
            shading.getLightColor(),
            newHit->getPrimitive()->getColor(),
            shading.getAmbient(),
            shading.getDepth(),
            false,
            shading.getSelfPrim()
        );
        rc = newHit->getMaterial()->applyModels(newShade, newHit, tracer, depth + 1);
    } else {
        rc = tracer.getSkyColor(reflectedRay);
    }

    return color * (1 - this->_reflectivity) + rc * this->_reflectivity;
}

RayTracer::Color RayTracer::Material::applyRefractivity(const Shading &shading, const std::shared_ptr<Hit> &hit, const Tracer &tracer, const Color &color, int depth) const
{
    if (depth >= shading.getDepth())
        return color;

    // N = normal
    // V = direction de la caméra
    Math::Vector3D N = hit->getNormal().normalized();
    Math::Vector3D V = shading.getViewDir().normalized() * -1;
    double cosi = N.dot(V);
    double ior_in = 1;
    double ior_out = this->_ior;

    if (cosi < 0) {
        cosi = -cosi;
    } else {
        double tmp = ior_in;
        ior_in = ior_out;
        ior_out = tmp;
        N = N * -1;
    }

    // eta = ior_in / ior_out
    // k = (ior_in / ior_out)² * (1 - (V ⋅ N)²)
    double eta = ior_in / ior_out;
    double k = eta * eta * (1 - cosi * cosi);

    if (k > 1)
        return color;

    // Loi de Snell-Descartes
    // T -> vecteur réfracté
    // T = eta * (V - N * (V ⋅ N)) - N * sqrt(1 - k)
    Math::Vector3D T = (V * eta + N * (eta * cosi - std::sqrt(1  - k))).normalized();
    Ray refractedRay(shading.getHitPoint() - N * EPSILON, T);
    Result res = tracer.trace(hit->getPrimitive(), refractedRay, depth + 1);
    Color rc;

    if (res.isHit()) {
        const std::shared_ptr<Hit> &newHit = res.getHit();
        Shading newShade(
            newHit->getPoint(),
            newHit->getNormal(),
            T.inverted(),
            shading.getLightDir(),
            shading.getLightColor(),
            newHit->getPrimitive()->getColor(),
            shading.getAmbient(),
            shading.getDepth(),
            false,
            shading.getSelfPrim()
        );
        rc = newHit->getMaterial()->applyModels(newShade, newHit, tracer, depth + 1);
    } else {
        rc = tracer.getSkyColor(refractedRay);
    }

    return color * (1 - this->_refractivity) + rc * this->_refractivity;
}

RayTracer::Color RayTracer::Material::applyTransparency(const Shading &shading, const std::shared_ptr<Hit> &hit, const Tracer &tracer, const Color &color, int depth) const
{
    if (depth >= shading.getDepth())
        return color;

    Math::Vector3D T = shading.getViewDir().normalized();
    Ray transparentRay(shading.getHitPoint() + T * EPSILON, T);
    Result res = tracer.trace(hit->getPrimitive(), transparentRay, depth + 1);
    Color tc;

    if (res.isHit()) {
        const std::shared_ptr<Hit> &newHit = res.getHit();
        Shading newShade(
            newHit->getPoint(),
            newHit->getNormal(),
            T,
            shading.getLightDir(),
            shading.getLightColor(),
            newHit->getPrimitive()->getColor(),
            shading.getAmbient(),
            shading.getDepth(),
            false,
            shading.getSelfPrim()
        );
        tc = newHit->getMaterial()->applyModels(newShade, newHit, tracer, depth + 1);
    } else {
        tc = tracer.getSkyColor(transparentRay);
    }

    return (tc * (color / 255)) * this->_transparency + color * (1 - this->_transparency);
}

void RayTracer::Material::display(void) const
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}
