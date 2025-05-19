/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Triangle.cpp
*/

// Headers
#include "Triangle.hpp"

// Libraries
#include <memory>

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IPrimitives> createPrimitive(void)
    {
        return std::make_shared<RayTracer::Triangle>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Triangle &triangle)
{
    return os << "(Triangle: (Color: " << triangle.getColor() << "), (a: " << triangle.getA() << "), (b: " << triangle.getB() << "), (c: " << triangle.getC() << "), (Axis: " << triangle.getAxis() << "), (Position: " << triangle.getPosition() << "), (Texture: " << triangle.getTexture() << "))";
}

// Constructors
RayTracer::Triangle::Triangle()
{
    this->_color = RayTracer::Color();
    this->_a = RayTracer::Math::Point3D();
    this->_b = RayTracer::Math::Point3D();
    this->_c = RayTracer::Math::Point3D();
    this->_normal = RayTracer::Math::Vector3D();
    this->_axis = RayTracer::Math::NONE;
    this->_centroid = RayTracer::Math::Point3D();
    this->_position = RayTracer::Math::Vector3D();
    this->_material = "";
    this->_texture = "";
    this->_scale = 0;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Triangle::Triangle(Color color, RayTracer::Math::Axis axis, Math::Point3D a, Math::Point3D b, Math::Point3D c, Math::Vector3D normal, Math::Point3D centroid, Math::Vector3D position, Math::Vector3D rotation, std::string material, std::string texture, double scale)
{
    this->_color = color;
    this->_a = a;
    this->_b = b;
    this->_c = c;
    this->_normal = normal;
    this->_axis = axis;
    this->_position = position;
    this->_centroid = centroid;
    this->_rotationMatrix = Math::RotationMatrix(rotation);
    this->_material = material;
    this->_texture = texture;
    this->_scale = scale;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Triangle::Triangle(const Triangle &triangle)
{
    this->setColor(triangle.getColor());
    this->setA(triangle.getA());
    this->setB(triangle.getB());
    this->setC(triangle.getC());
    this->setNormal(triangle.getNormal());
    this->setAxis(triangle.getAxis());
    this->setPosition(triangle.getPosition());
    this->setCentroid(triangle.getCentroid());
    this->setMaterial(triangle.getMaterial());
    this->setTexture(triangle.getTexture());
}

RayTracer::Triangle::Triangle(Triangle &&triangle)
{
    this->setColor(triangle.getColor());
    this->setA(triangle.getA());
    this->setB(triangle.getB());
    this->setC(triangle.getC());
    this->setNormal(triangle.getNormal());
    this->setAxis(triangle.getAxis());
    this->setPosition(triangle.getPosition());
    this->setCentroid(triangle.getCentroid());
    this->setMaterial(triangle.getMaterial());
    this->setTexture(triangle.getTexture());
}

// Destructors
RayTracer::Triangle::~Triangle()
{
}

// Operators
RayTracer::Triangle &RayTracer::Triangle::operator=(const Triangle &triangle)
{
    this->setColor(triangle.getColor());
    this->setA(triangle.getA());
    this->setB(triangle.getB());
    this->setC(triangle.getC());
    this->setNormal(triangle.getNormal());
    this->setAxis(triangle.getAxis());
    this->setPosition(triangle.getPosition());
    this->setCentroid(triangle.getCentroid());
    this->setMaterial(triangle.getMaterial());
    this->setTexture(triangle.getTexture());
    return *this;
}

RayTracer::Triangle &RayTracer::Triangle::operator=(Triangle &&triangle)
{
    this->setColor(triangle.getColor());
    this->setA(triangle.getA());
    this->setB(triangle.getB());
    this->setC(triangle.getC());
    this->setNormal(triangle.getNormal());
    this->setAxis(triangle.getAxis());
    this->setPosition(triangle.getPosition());
    this->setCentroid(triangle.getCentroid());
    this->setMaterial(triangle.getMaterial());
    this->setTexture(triangle.getTexture());
    return *this;
}

bool RayTracer::Triangle::operator==(const Triangle &obj) const
{
    return this->getAxis() == obj.getAxis() && this->getColor() == obj.getColor() && this->getMaterial() == obj.getMaterial() && this->getCentroid() == obj.getCentroid() && this->getTexture() == obj.getTexture();
}

bool RayTracer::Triangle::operator!=(const Triangle &obj) const
{
    return this->getAxis() != obj.getAxis() || this->getColor() != obj.getColor() || this->getMaterial() != obj.getMaterial() || this->getCentroid() != obj.getCentroid() || this->getTexture() != obj.getTexture();
}

// Getters
RayTracer::Color RayTracer::Triangle::getColor(void) const
{
    return this->_color;
}

RayTracer::Math::Point3D RayTracer::Triangle::getA(void) const
{
    return this->_a;
}

RayTracer::Math::Point3D RayTracer::Triangle::getB(void) const
{
    return this->_b;
}

RayTracer::Math::Point3D RayTracer::Triangle::getC(void) const
{
    return this->_c;
}

RayTracer::Math::Vector3D RayTracer::Triangle::getNormal(void) const
{
    return this->_normal;
}

RayTracer::Math::Point3D RayTracer::Triangle::getCentroid(void) const
{
    return this->_centroid;
}

RayTracer::Math::Axis RayTracer::Triangle::getAxis(void) const
{
    return this->_axis;
}

RayTracer::Math::Vector3D RayTracer::Triangle::getPosition(void) const
{
    return this->_position;
}

std::string RayTracer::Triangle::getType(void) const
{
    return "Triangle";
}

std::string RayTracer::Triangle::getMaterial(void) const
{
    return this->_material;
}

std::string RayTracer::Triangle::getTexture(void) const
{
    return this->_texture;
}

// Setters
void RayTracer::Triangle::setColor(const RayTracer::Color &color)
{
    this->_color = color;
}

void RayTracer::Triangle::setA(const RayTracer::Math::Point3D &a)
{
    this->_a = a +  this->_position;

}

void RayTracer::Triangle::setB(const RayTracer::Math::Point3D &b)
{
    this->_b = b +  this->_position;
}

void RayTracer::Triangle::setC(const RayTracer::Math::Point3D &c)
{
    this->_c = c +  this->_position;
}

void RayTracer::Triangle::setNormal(const RayTracer::Math::Vector3D &normal)
{
    this->_normal = normal;
}

void RayTracer::Triangle::setCentroid(const RayTracer::Math::Point3D &centroid)
{
    this->_centroid = centroid + this->_position;
}

void RayTracer::Triangle::setAxis(const RayTracer::Math::Axis &axis)
{
    this->_axis = axis;
}

void RayTracer::Triangle::setPosition(const Math::Vector3D &position)
{
    this->_position = position;
    this->_a = this->_a +  position;
    this->_b = this->_b + position;
    this->_c = this->_c + position;
    this->_centroid = this->_centroid + position;
}

void RayTracer::Triangle::setRotation(const Math::Vector3D rotation)
{
    this->_rotationMatrix = Math::RotationMatrix(rotation);

    auto localize = [&](Math::Point3D &p) {
        Math::Vector3D rel = p - this->_centroid;
        rel = this->_rotationMatrix.applyMatrix(rel);
        p = this->_centroid + rel;
    };

    localize(this->_a);
    localize(this->_b);
    localize(this->_c);

}

void RayTracer::Triangle::setMaterial(const std::string &material)
{
    this->_material = material;
}

void RayTracer::Triangle::setTexture(const std::string &texture)
{
    this->_texture = texture;
}

void RayTracer::Triangle::setScale(double scale)
{
    this->_scale = scale;
}

// Methods
void RayTracer::Triangle::scaling(void)
{
}

RayTracer::Math::Vector3D RayTracer::Triangle::normalAt(const RayTracer::Math::Point3D &point[[maybe_unused]]) const
{
    return this->_normal;
}

double RayTracer::Triangle::getHitDistance(const RayTracer::Ray &ray) const
{
    // Compute triangle edges
    RayTracer::Math::Point3D origin = this->_centroid + this->_rotationMatrix.applyInvertedMatrix(ray.getOrigin() - this->_centroid);
    RayTracer::Math::Vector3D direction = this->_rotationMatrix.applyInvertedMatrix(ray.getDirection());
    RayTracer::Ray localRay(origin, direction);

    Math::Vector3D edge1 = this->getB() - this->getA();
    Math::Vector3D edge2 = this->getC() - this->getA();

    // Begin Möller–Trumbore algorithm
    Math::Vector3D h = localRay.getDirection().cross(edge2);
    double det = edge1.dot(h);

    if (std::fabs(det) < 1e-6)
        return INFINITY;

    double invDet = 1.0 / det;
    Math::Vector3D s = localRay.getOrigin() - this->getA();
    double u = s.dot(h) * invDet;
    if (u < 0.0 || u > 1.0)
        return INFINITY;

    Math::Vector3D q = s.cross(edge1);
    double v = localRay.getDirection().dot(q) * invDet;
    if (v < 0.0 || (u + v) > 1.0)
        return INFINITY;

    double t = edge2.dot(q) * invDet;
    if (t < 0.0)
        return INFINITY;

    return t;
}

void RayTracer::Triangle::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

std::pair<double, double> RayTracer::Triangle::getUV(Math::Point3D &point) const
{
    Math::Vector3D v0 = this->getB() - this->getA();
    Math::Vector3D v1 = this->getC() - this->getA();
    Math::Vector3D v2 = this->_rotationMatrix.applyInvertedMatrix(point) - this->getA();

    double d00 = v0.dot(v0);
    double d01 = v0.dot(v1);
    double d11 = v1.dot(v1);
    double d20 = v2.dot(v0);
    double d21 = v2.dot(v1);

    double denom = d00 * d11 - d01 * d01;
    if (denom == 0.0)
        return {0.0, 0.0};

    double v = (d11 * d20 - d01 * d21) / denom;
    double w = (d00 * d21 - d01 * d20) / denom;
    double u = 1.0 - v - w;

    return {u, v};
}


// Attributes
void RayTracer::Triangle::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("axis", [&](Parsing::Object value) {this->setAxis(static_cast<Math::Axis>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setPosition(static_cast<Math::Vector3D>(value));});
    this->_setter.registerAttribute("positionA", [&](Parsing::Object value) {this->setA(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("positionB", [&](Parsing::Object value) {this->setB(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("positionC", [&](Parsing::Object value) {this->setC(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("normal", [&](Parsing::Object value) {this->setNormal(static_cast<Math::Vector3D>(value));});
    this->_setter.registerAttribute("rotation", [&](Parsing::Object value) {this->setRotation(static_cast<Math::Vector3D>(value));});
    this->_setter.registerAttribute("centroid", [&](Parsing::Object value) {this->setCentroid(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
    this->_setter.registerAttribute("texture", [&](Parsing::Object value) {this->setTexture(static_cast<std::string>(value));});
    this->_setter.registerAttribute("scale", [&](Parsing::Object value) {this->setScale(static_cast<double>(value));});
}

bool RayTracer::Triangle::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
