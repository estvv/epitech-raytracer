/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Pyramid.cpp
*/

// Headers
#include "Pyramid.hpp"

// Libraries
#include <memory>

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IPrimitives> createPrimitive(void)
    {
        return std::make_shared<RayTracer::Pyramid>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Pyramid &Pyramid)
{
    return os << "(Pyramid: (Color: " << Pyramid.getColor() << "), (Centroid: " << Pyramid.getCentroid() << "), (Axis: " << Pyramid.getAxis() << ")), (Material: " << Pyramid.getMaterial() << "), (Texture: " << Pyramid.getTexture() << "))";
}

// Constructors
RayTracer::Pyramid::Pyramid()
{
    this->_color = RayTracer::Color();
    this->_a = RayTracer::Math::Point3D();
    this->_b = RayTracer::Math::Point3D();
    this->_c = RayTracer::Math::Point3D();
    this->_d = RayTracer::Math::Point3D();
    this->_e = RayTracer::Math::Point3D();
    this->_axis = RayTracer::Math::NONE;
    this->_centroid = RayTracer::Math::Point3D();
    this->_rotationMatrix = RayTracer::Math::RotationMatrix();
    this->_material = "";
    this->_texture = "";
    this->_scale = 0;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Pyramid::Pyramid(Color color, Math::Point3D centroid, Math::Axis axis, std::string material, std::string texture, double scale)
{
    this->_color = color;
    this->_axis = axis;
    this->_centroid = centroid;
    this->_a = RayTracer::Math::Point3D(centroid.getX() - 0.5, centroid.getY() - 0.5, centroid.getZ());
    this->_b = RayTracer::Math::Point3D(centroid.getX() + 0.5, centroid.getY() - 0.5, centroid.getZ());
    this->_c = RayTracer::Math::Point3D(centroid.getX() + 0.5, centroid.getY() + 0.5, centroid.getZ());
    this->_d = RayTracer::Math::Point3D(centroid.getX() - 0.5, centroid.getY() + 0.5, centroid.getZ());
    this->_e = RayTracer::Math::Point3D(centroid.getX(), centroid.getY(), centroid.getZ() + 1);
    this->_material = material;
    this->_texture = texture;
    this->_scale = scale;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Pyramid::Pyramid(const Pyramid &Pyramid)
{
    this->setColor(Pyramid.getColor());
    this->setCentroid(Pyramid.getCentroid());
    this->setAxis(Pyramid.getAxis());
    this->setMaterial(Pyramid.getMaterial());
    this->setTexture(Pyramid.getTexture());
}

RayTracer::Pyramid::Pyramid(Pyramid &&Pyramid)
{
    this->setColor(Pyramid.getColor());
    this->setCentroid(Pyramid.getCentroid());
    this->setAxis(Pyramid.getAxis());
    this->setMaterial(Pyramid.getMaterial());
    this->setTexture(Pyramid.getTexture());
}

// Destructors
RayTracer::Pyramid::~Pyramid()
{
}

// Operators
RayTracer::Pyramid &RayTracer::Pyramid::operator=(const Pyramid &Pyramid)
{
    this->setColor(Pyramid.getColor());
    this->setCentroid(Pyramid.getCentroid());
    this->setAxis(Pyramid.getAxis());
    this->setMaterial(Pyramid.getMaterial());
    this->setTexture(Pyramid.getTexture());
    return *this;
}

RayTracer::Pyramid &RayTracer::Pyramid::operator=(Pyramid &&Pyramid)
{
    this->setColor(Pyramid.getColor());
    this->setCentroid(Pyramid.getCentroid());
    this->setAxis(Pyramid.getAxis());
    this->setMaterial(Pyramid.getMaterial());
    this->setTexture(Pyramid.getTexture());
    return *this;
}

bool RayTracer::Pyramid::operator==(const Pyramid &obj) const
{
    return this->getAxis() == obj.getAxis() && this->getColor() == obj.getColor() && this->getMaterial() == obj.getMaterial() && this->getCentroid() == obj.getCentroid() && this->getTexture() == obj.getTexture();
}

bool RayTracer::Pyramid::operator!=(const Pyramid &obj) const
{
    return this->getAxis() != obj.getAxis() || this->getColor() != obj.getColor() || this->getMaterial() != obj.getMaterial() || this->getCentroid() != obj.getCentroid() || this->getTexture() != obj.getTexture();
}

// Getters
RayTracer::Color RayTracer::Pyramid::getColor(void) const
{
    return this->_color;
}

RayTracer::Math::Point3D RayTracer::Pyramid::getCentroid(void) const
{
    return this->_centroid;
}

RayTracer::Math::Axis RayTracer::Pyramid::getAxis(void) const
{
    return this->_axis;
}

std::string RayTracer::Pyramid::getMaterial(void) const
{
    return this->_material;
}

std::string RayTracer::Pyramid::getType(void) const
{
    return "Pyramid";
}

std::string RayTracer::Pyramid::getTexture(void) const
{
    return this->_texture;
}

// Setters
void RayTracer::Pyramid::setColor(const RayTracer::Color color)
{
    this->_color = color;
}

void RayTracer::Pyramid::setCentroid(const RayTracer::Math::Point3D centroid)
{
    this->_centroid = centroid;
    this->_a = RayTracer::Math::Point3D(centroid.getX() - 0.5, centroid.getY() - 0.5, centroid.getZ());
    this->_b = RayTracer::Math::Point3D(centroid.getX() + 0.5, centroid.getY() - 0.5, centroid.getZ());
    this->_c = RayTracer::Math::Point3D(centroid.getX() + 0.5, centroid.getY() + 0.5, centroid.getZ());
    this->_d = RayTracer::Math::Point3D(centroid.getX() - 0.5, centroid.getY() + 0.5, centroid.getZ());
    this->_e = RayTracer::Math::Point3D(centroid.getX(), centroid.getY(), centroid.getZ() + 1);
}

void RayTracer::Pyramid::setAxis(const RayTracer::Math::Axis &axis)
{
    this->_axis = axis;
}

void RayTracer::Pyramid::setRotation(const Math::Vector3D rotation)
{
    this->_rotationMatrix = Math::RotationMatrix(rotation);

    // Transform base and apex points relative to centroid
    auto localize = [&](Math::Point3D &p) {
        Math::Vector3D rel = p - this->_centroid;
        rel = this->_rotationMatrix.applyMatrix(rel);
        p = this->_centroid + rel;
    };

    localize(this->_a);
    localize(this->_b);
    localize(this->_c);
    localize(this->_d);
    localize(this->_e);
}


void RayTracer::Pyramid::setMaterial(const std::string &material)
{
    this->_material = material;
}

void RayTracer::Pyramid::setTexture(const std::string &texture)
{
    this->_texture = texture;
}

void RayTracer::Pyramid::setScale(double scale)
{
    this->_scale = scale;
}

// Methods
void RayTracer::Pyramid::scaling(void)
{
}

RayTracer::Math::Vector3D RayTracer::Pyramid::normalAt(const RayTracer::Math::Point3D &point [[maybe_unused]]) const
{
    const auto &[p1, p2, p3] = this->_lastFace;

    // Compute local-space normal
    RayTracer::Math::Vector3D edge1 = p2 - p1;
    RayTracer::Math::Vector3D edge2 = p3 - p1;
    RayTracer::Math::Vector3D localNormal = edge1.cross(edge2).normalized();

    // Transform normal to world space correctly (with inverse transpose)
    RayTracer::Math::Vector3D worldNormal = this->_rotationMatrix.applyMatrix(localNormal).normalized();

    return worldNormal;
}



double RayTracer::Pyramid::HitFace(const RayTracer::Ray &ray, RayTracer::Math::Point3D p1, RayTracer::Math::Point3D p2, RayTracer::Math::Point3D p3) const
{
    // Transform triangle vertices to local space
    RayTracer::Math::Vector3D edge1 = p2 - p1;
    RayTracer::Math::Vector3D edge2 = p3 - p1;

    RayTracer::Math::Vector3D h = ray.getDirection().cross(edge2);
    double det = edge1.dot(h);

    if (std::fabs(det) < 1e-6)
        return INFINITY;

    double invDet = 1.0 / det;
    RayTracer::Math::Vector3D s = ray.getOrigin() - p1;
    double u = s.dot(h) * invDet;
    if (u < 0.0 || u > 1.0)
        return INFINITY;

    RayTracer::Math::Vector3D q = s.cross(edge1);
    double v = ray.getDirection().dot(q) * invDet;
    if (v < 0.0 || (u + v) > 1.0)
        return INFINITY;

    double t = edge2.dot(q) * invDet;
    if (t < 0.0)
        return INFINITY;

    return t;
}


double RayTracer::Pyramid::getHitDistance(const RayTracer::Ray &ray) const
{
    double closestT = INFINITY;

    RayTracer::Math::Point3D origin = this->_centroid + this->_rotationMatrix.applyInvertedMatrix(ray.getOrigin() - this->_centroid);
    RayTracer::Math::Vector3D direction = this->_rotationMatrix.applyInvertedMatrix(ray.getDirection());
    RayTracer::Ray localRay(origin, direction);

    double t = this->HitFace(localRay, this->_a, this->_b, this->_c);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_a, this->_b, this->_c};
        closestT = t;
    }

    t = this->HitFace(localRay, this->_a, this->_c, this->_d);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_a, this->_c, this->_d};
        closestT = t;
    }

    t = this->HitFace(localRay, this->_a, this->_b, this->_e);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_a, this->_b, this->_e};
        closestT = t;
    }

    t = this->HitFace(localRay, this->_b, this->_c, this->_e);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_b, this->_c, this->_e};
        closestT = t;
    }

    t = this->HitFace(localRay, this->_c, this->_d, this->_e);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_c, this->_d, this->_e};
        closestT = t;
    }

    t = this->HitFace(localRay, this->_d, this->_a, this->_e);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_d, this->_a, this->_e};
        closestT = t;
    }

    return closestT;
}

RayTracer::Math::RotationMatrix RayTracer::Pyramid::getMatrix(void)
{
    return this->_rotationMatrix;
}

void RayTracer::Pyramid::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

std::pair<double, double> RayTracer::Pyramid::getUV(Math::Point3D &point) const
{
    auto &[p1, p2, p3] = this->_lastFace;

    Math::Vector3D v0 = p2 - p1;
    Math::Vector3D v1 = p3 - p1;
    Math::Vector3D v2 = this->_rotationMatrix.applyInvertedMatrix(point) - p1;

    double d00 = v0.dot(v0);
    double d01 = v0.dot(v1);
    double d11 = v1.dot(v1);
    double d20 = v2.dot(v0);
    double d21 = v2.dot(v1);

    double denom = d00 * d11 - d01 * d01;

    if (std::abs(denom) < 1e-6)
        return {0.0, 0.0};

    double v = (d11 * d20 - d01 * d21) / denom;
    double w = (d00 * d21 - d01 * d20) / denom;
    double u = 1.0 - v - w;

    return {u, v};
}

// Attributes
void RayTracer::Pyramid::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("axis", [&](Parsing::Object value) {this->setAxis(static_cast<Math::Axis>(value));});
    this->_setter.registerAttribute("rotation", [&](Parsing::Object value) {this->setRotation(static_cast<Math::Vector3D>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setCentroid(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
    this->_setter.registerAttribute("texture", [&](Parsing::Object value) {this->setTexture(static_cast<std::string>(value));});
    this->_setter.registerAttribute("scale", [&](Parsing::Object value) {this->setScale(static_cast<double>(value));});
}

bool RayTracer::Pyramid::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
