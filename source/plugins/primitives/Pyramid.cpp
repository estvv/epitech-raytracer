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
    return os << "(Pyramid: (Color: " << Pyramid.getColor() << "), (Centroid: " << Pyramid.getCentroid() << "), (Axis: " << Pyramid.getAxis() << ")), (Material: " << Pyramid.getMaterial() << "), (Rotation: " << Pyramid.getRotation() << "), (Texture: " << Pyramid.getTexture() << "))";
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
    this->_material = "";
    this->_texture = "";
    this->initAttributes();
    this->rotation();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Pyramid::Pyramid(Color color, Math::Point3D centroid, Math::Axis axis, double rotation, std::string material, std::string texture)
{
    this->_color = color;
    this->_axis = axis;
    this->_centroid = centroid;
    this->_a = RayTracer::Math::Point3D(centroid.getX() - 0.5, centroid.getY() - 0.5, centroid.getZ());
    this->_b = RayTracer::Math::Point3D(centroid.getX() + 0.5, centroid.getY() - 0.5, centroid.getZ());
    this->_c = RayTracer::Math::Point3D(centroid.getX() + 0.5, centroid.getY() + 0.5, centroid.getZ());
    this->_d = RayTracer::Math::Point3D(centroid.getX() - 0.5, centroid.getY() + 0.5, centroid.getZ());
    this->_e = RayTracer::Math::Point3D(centroid.getX(), centroid.getY(), centroid.getZ() + 1);
    this->_rotation = rotation;
    this->_material = material;
    this->_texture = texture;
    this->rotation();
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Pyramid::Pyramid(const Pyramid &Pyramid)
{
    this->setColor(Pyramid.getColor());
    this->setCentroid(Pyramid.getCentroid());
    this->setAxis(Pyramid.getAxis());
    this->setRotation(Pyramid.getRotation());
    this->setMaterial(Pyramid.getMaterial());
    this->setTexture(Pyramid.getTexture());
}

RayTracer::Pyramid::Pyramid(Pyramid &&Pyramid)
{
    this->setColor(Pyramid.getColor());
    this->setCentroid(Pyramid.getCentroid());
    this->setAxis(Pyramid.getAxis());
    this->setRotation(Pyramid.getRotation());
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
    this->setRotation(Pyramid.getRotation());
    this->setMaterial(Pyramid.getMaterial());
    this->setTexture(Pyramid.getTexture());
    return *this;
}

RayTracer::Pyramid &RayTracer::Pyramid::operator=(Pyramid &&Pyramid)
{
    this->setColor(Pyramid.getColor());
    this->setCentroid(Pyramid.getCentroid());
    this->setAxis(Pyramid.getAxis());
    this->setRotation(Pyramid.getRotation());
    this->setMaterial(Pyramid.getMaterial());
    this->setTexture(Pyramid.getTexture());
    return *this;
}

bool RayTracer::Pyramid::operator==(const Pyramid &obj) const
{
    return this->getRotation() == obj.getRotation() && this->getAxis() == obj.getAxis() && this->getColor() == obj.getColor() && this->getMaterial() == obj.getMaterial() && this->getCentroid() == obj.getCentroid() && this->getTexture() == obj.getTexture();
}

bool RayTracer::Pyramid::operator!=(const Pyramid &obj) const
{
    return this->getRotation() != obj.getRotation() || this->getAxis() != obj.getAxis() || this->getColor() != obj.getColor() || this->getMaterial() != obj.getMaterial() || this->getCentroid() != obj.getCentroid() || this->getTexture() != obj.getTexture();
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

double RayTracer::Pyramid::getRotation(void) const
{
    return this->_rotation;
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
    this->rotation();
}

void RayTracer::Pyramid::setAxis(const RayTracer::Math::Axis &axis)
{
    this->_axis = axis;
}

void RayTracer::Pyramid::setRotation(const double &rotation)
{
    this->_rotation = rotation;
}

void RayTracer::Pyramid::setMaterial(const std::string &material)
{
    this->_material = material;
}

void RayTracer::Pyramid::setTexture(const std::string &texture)
{
    this->_texture = texture;
}

// Methods
RayTracer::Math::Vector3D RayTracer::Pyramid::normalAt(const RayTracer::Math::Point3D &point[[maybe_unused]]) const
{
    auto &[p1, p2, p3] = this->_lastFace;

    RayTracer::Math::Vector3D edge1 = p2 - p1;
    RayTracer::Math::Vector3D edge2 = p3 - p1;

    return edge1.cross(edge2).normalized();
}

double HitFace(const RayTracer::Ray &ray, RayTracer::Math::Point3D p1, RayTracer::Math::Point3D p2, RayTracer::Math::Point3D p3)
{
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

    //base triangle
    double t = HitFace(ray, this->_a, this->_b, this->_c);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_a, this->_b, this->_c};
            closestT = t;
    }

    t = HitFace(ray, this->_a, this->_c, this->_d);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_a, this->_c, this->_d};
        closestT = t;
    }


    //side faces
    t = HitFace(ray, this->_a, this->_b, this->_e);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_a, this->_b, this->_e};
        closestT = t;
    }

    t = HitFace(ray, this->_b, this->_c, this->_e);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_b, this->_c, this->_e};
        closestT = t;
    }

    t = HitFace(ray, this->_c, this->_d, this->_e);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_c, this->_d, this->_e};
        closestT = t;
    }

    t = HitFace(ray, this->_d, this->_a, this->_e);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_d, this->_a, this->_e};
        closestT = t;
    }

    return closestT;
}

void RayTracer::Pyramid::rotation(void)
{
    this->_a.rotation(this->_rotation, this->_centroid, this->_axis);
    this->_b.rotation(this->_rotation, this->_centroid, this->_axis);
    this->_c.rotation(this->_rotation, this->_centroid, this->_axis);
    this->_d.rotation(this->_rotation, this->_centroid, this->_axis);
    this->_e.rotation(this->_rotation, this->_centroid, this->_axis);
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
    Math::Vector3D v2 = point - p1;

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
    this->_setter.registerAttribute("rotation", [&](Parsing::Object value) {this->setRotation(static_cast<double>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setCentroid(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
    this->_setter.registerAttribute("texture", [&](Parsing::Object value) {this->setTexture(static_cast<std::string>(value));});
    this->_setter.registerAttribute("angle", [&](Parsing::Object value) {this->setRotation(static_cast<double>(value));});
}

bool RayTracer::Pyramid::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
