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
    return os << "(Triangle: (Color: " << triangle.getColor() << "), (a: " << triangle.getA() << "), (b: " << triangle.getB() << "), (c: " << triangle.getC() << "), (Axis: " << triangle.getAxis() << "), (Position: " << triangle.getPosition() << "))";
}

// Constructors
RayTracer::Triangle::Triangle()
{
    this->_color = RayTracer::Color();
    this->_a = RayTracer::Math::Point3D();
    this->_b = RayTracer::Math::Point3D();
    this->_c = RayTracer::Math::Point3D();
    this->_axis = RayTracer::Math::NONE;
    this->_position = 0;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Triangle::Triangle(Color color, RayTracer::Math::Axis axis, Math::Point3D a, Math::Point3D b, Math::Point3D c, double position)
{
    this->_color = color;
    this->_a = a;
    this->_b = b;
    this->_c = c;
    this->_axis = axis;
    this->_position = position;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Triangle::Triangle(const Triangle &triangle)
{
    this->setColor(triangle.getColor());
    this->setA(triangle.getA());
    this->setB(triangle.getB());
    this->setC(triangle.getC());
    this->setAxis(triangle.getAxis());
    this->setPosition(triangle.getPosition());
}

RayTracer::Triangle::Triangle(Triangle &&triangle)
{
    this->setColor(triangle.getColor());
    this->setA(triangle.getA());
    this->setB(triangle.getB());
    this->setC(triangle.getB());
    this->setAxis(triangle.getAxis());
    this->setPosition(triangle.getPosition());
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
    this->setAxis(triangle.getAxis());
    this->setPosition(triangle.getPosition());
    return *this;
}

RayTracer::Triangle &RayTracer::Triangle::operator=(Triangle &&triangle)
{
    this->setColor(triangle.getColor());
    this->setA(triangle.getA());
    this->setB(triangle.getB());
    this->setC(triangle.getC());
    this->setAxis(triangle.getAxis());
    this->setPosition(triangle.getPosition());
    return *this;
}

bool RayTracer::Triangle::operator==(const Triangle &triangle) const
{
    return this->getA() == triangle.getA() && this->getB() == triangle.getB() && this->getC() == triangle.getC() && this->getColor() == triangle.getColor() && this->getAxis() == triangle.getAxis() && this->getPosition() == triangle.getPosition();
}

bool RayTracer::Triangle::operator!=(const Triangle &triangle) const
{
    return this->getA() != triangle.getA() || this->getB() != triangle.getB() || this->getC() != triangle.getC() || this->getColor() != triangle.getColor() || this->getAxis() != triangle.getAxis() || this->getPosition() != triangle.getPosition();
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

RayTracer::Math::Axis RayTracer::Triangle::getAxis(void) const
{
    return this->_axis;
}

double RayTracer::Triangle::getPosition(void) const
{
    return this->_position;
}

// Setters
void RayTracer::Triangle::setColor(const RayTracer::Color &color)
{
    this->_color = color;
}

void RayTracer::Triangle::setA(const RayTracer::Math::Point3D &a)
{
    this->_a = a;
}

void RayTracer::Triangle::setB(const RayTracer::Math::Point3D &b)
{
    this->_b = b;
}

void RayTracer::Triangle::setC(const RayTracer::Math::Point3D &c)
{
    this->_c = c;
}

void RayTracer::Triangle::setAxis(const RayTracer::Math::Axis &axis)
{
    this->_axis = axis;
}

void RayTracer::Triangle::setPosition(const double &position)
{
    this->_position = position;
}

std::string RayTracer::Triangle::getType(void) const
{
    return "Triangle";
}

// Methods
RayTracer::Math::Vector3D RayTracer::Triangle::normalAt(const RayTracer::Math::Point3D &point[[maybe_unused]]) const
{
    if (this->_axis == RayTracer::Math::Axis::Z)
        return {0, 0, 1};
    else if (this->_axis == RayTracer::Math::Axis::Y)
        return {0, -1, 0};
    else if (this->_axis == RayTracer::Math::Axis::X)
        return {1, 0, 0};
    else
        return {0, 0, 0};
}



double RayTracer::Triangle::getHitDistance(const RayTracer::Ray &ray) const
{
    Math::Vector3D edge1 = this->_b - this->_a;
    Math::Vector3D edge2 = this->_c - this->_a;
    
    Math::Vector3D h = ray.getDirection().cross(edge2);
    double det = edge1.dot(h);

    if (std::abs(det) < 1e-6)
        return INFINITY;

    double invDet = 1.0 / det;

    Math::Vector3D s = ray.getOrigin() - this->_a;
    double u = s.dot(h) * invDet;
    if (u < 0.0 || u > 1.0)
        return INFINITY;

    Math::Vector3D q = s.cross(edge1);
    double v = ray.getDirection().dot(q) * invDet;
    if (v < 0.0 || u + v > 1.0)
        return INFINITY;

    double t = edge2.dot(q) * invDet;
    if (t < 0) 
        return INFINITY;

    return t;
}

// Attributes
void RayTracer::Triangle::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("axis", [&](Parsing::Object value) {this->setAxis(static_cast<Math::Axis>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setPosition(static_cast<double>(value));});
    this->_setter.registerAttribute("positionA", [&](Parsing::Object value) {this->setA(static_cast<RayTracer::Math::Point3D>(value));});
    this->_setter.registerAttribute("positionB", [&](Parsing::Object value) {this->setB(static_cast<RayTracer::Math::Point3D>(value));});
    this->_setter.registerAttribute("positionC", [&](Parsing::Object value) {this->setC(static_cast<RayTracer::Math::Point3D>(value));});
}

bool RayTracer::Triangle::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
