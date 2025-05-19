/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
*/

// Libraries
#include <memory>
#include <string>
#include <functional>

// Headers
#include "Sphere.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IPrimitives> createPrimitive(void)
    {
        return std::make_shared<RayTracer::Sphere>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Sphere &sphere)
{
    return os << "(Sphere: (Color: " << sphere.getColor() << "), (Center: " << sphere.getCenter() << "), (Radius: " << sphere.getRadius() << "), (Material: " << sphere.getMaterial() << "), (Texture: " << sphere.getTexture() << "))";
}

// Constructors
RayTracer::Sphere::Sphere()
{
    this->_center = RayTracer::Math::Point3D();
    this->_radius = 0;
    this->_material = "";
    this->_texture = "";
    this->_scale = 0;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Sphere::Sphere(Color color, double radius, Math::Point3D center, std::string material, std::string texture, double scale)
{
    this->_color = color;
    this->_center = center;
    this->_radius = radius;
    this->_material = material;
    this->_texture = texture;
    this->_scale = scale;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Sphere::Sphere(const Sphere &sphere)
{
    this->setCenter(sphere.getCenter());
    this->setRadius(sphere.getRadius());
    this->setColor(sphere.getColor());
    this->setMaterial(sphere.getMaterial());
    this->setTexture(sphere.getTexture());
}

RayTracer::Sphere::Sphere(Sphere &&sphere)
{
    this->setCenter(sphere.getCenter());
    this->setRadius(sphere.getRadius());
    this->setColor(sphere.getColor());
    this->setMaterial(sphere.getMaterial());
    this->setTexture(sphere.getTexture());
}

// Destructors
RayTracer::Sphere::~Sphere()
{
}

// Operators
RayTracer::Sphere &RayTracer::Sphere::operator=(const Sphere &sphere)
{
    this->setCenter(sphere.getCenter());
    this->setRadius(sphere.getRadius());
    this->setColor(sphere.getColor());
    this->setMaterial(sphere.getMaterial());
    this->setTexture(sphere.getTexture());
    return *this;
}

RayTracer::Sphere &RayTracer::Sphere::operator=(Sphere &&sphere)
{
    this->setCenter(sphere.getCenter());
    this->setRadius(sphere.getRadius());
    this->setColor(sphere.getColor());
    this->setMaterial(sphere.getMaterial());
    this->setTexture(sphere.getTexture());
    return *this;
}

bool RayTracer::Sphere::operator==(const Sphere &obj) const
{
    return  this->getColor() == obj.getColor() && this->getMaterial() == obj.getMaterial() && this->getCenter() == obj.getCenter() && this->getTexture() == obj.getTexture();
}

bool RayTracer::Sphere::operator!=(const Sphere &obj) const
{
    return this->getColor() != obj.getColor() || this->getMaterial() != obj.getMaterial() || this->getCenter() != obj.getCenter() || this->getTexture() != obj.getTexture();
}

// Getters
RayTracer::Math::Point3D RayTracer::Sphere::getCenter(void) const
{
    return this->_center;
}

double RayTracer::Sphere::getRadius(void) const
{
    return this->_radius;
}

RayTracer::Color RayTracer::Sphere::getColor(void) const
{
    return this->_color;
}

std::string RayTracer::Sphere::getType(void) const
{
    return "Sphere";
}

std::string RayTracer::Sphere::getMaterial(void) const
{
    return this->_material;
}

std::string RayTracer::Sphere::getTexture(void) const
{
    return this->_texture;
}

// Setters
void RayTracer::Sphere::setCenter(const Math::Point3D &center)
{
    this->_center = center;
}

void RayTracer::Sphere::setRadius(double radius)
{
    this->_radius = radius;
}

void RayTracer::Sphere::setColor(const Color &color)
{
    this->_color = color;
}

void RayTracer::Sphere::setMaterial(const std::string &material)
{
    this->_material = material;
}

void RayTracer::Sphere::setTexture(const std::string &texture)
{
    this->_texture = texture;
}

void RayTracer::Sphere::setScale(double scale)
{
    this->_scale = scale;
}

// Methods
void RayTracer::Sphere::scaling(void)
{
    this->_radius *= this->_scale;
}

RayTracer::Math::Vector3D RayTracer::Sphere::normalAt(const RayTracer::Math::Point3D &point) const
{
    return (point - this->_center).normalized();
}

double RayTracer::Sphere::getHitDistance(const RayTracer::Ray &ray) const
{
    RayTracer::Math::Vector3D oc = ray.getOrigin() - this->_center;
    double a = ray.getDirection().dot(ray.getDirection());
    double b = 2 * oc.dot(ray.getDirection());
    double c = oc.dot(oc) - this->_radius * this->_radius;
    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0) {
        return INFINITY;
    } else {
        double sqrtDiscriminant = std::sqrt(discriminant);
        double t1 = (-b - sqrtDiscriminant) / (2 * a);
        double t2 = (-b + sqrtDiscriminant) / (2 * a);

        if (t1 > EPSILON)
            return t1;
        if (t2 > EPSILON)
            return t2;
        return INFINITY;
    }
    return INFINITY;
}

void RayTracer::Sphere::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

std::pair<double, double> RayTracer::Sphere::getUV(Math::Point3D &point) const
{
    Math::Vector3D n = this->normalAt(point);

    double u = 0.5 + std::atan2(n.getZ(), n.getX()) / (2 * M_PI);
    double v = 0.5 - std::asin(n.getY()) / M_PI;

    return {u, v};
}

// Attributes
void RayTracer::Sphere::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setCenter(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("radius", [&](Parsing::Object value) {this->setRadius(static_cast<double>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
    this->_setter.registerAttribute("texture", [&](Parsing::Object value) {this->setTexture(static_cast<std::string>(value));});
    this->_setter.registerAttribute("scale", [&](Parsing::Object value) {this->setScale(static_cast<double>(value));});
}

RayTracer::Math::RotationMatrix RayTracer::Sphere::getMatrix(void) {return Math::RotationMatrix();}

bool RayTracer::Sphere::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
