/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cone
*/

// Libraries
#include <memory>
#include <string>
#include <functional>

// Headers
#include "Cone.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IPrimitives> createPrimitive(void)
    {
        return std::make_shared<RayTracer::Cone>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Cone &cone)
{
    return os << "(Cone: (Color: " << cone.getColor() << "), (Center: " << cone.getCenter() << "), (Radius: " << cone.getRadius() << "), (Rotation: " << cone.getRotation() << "), (Axis: " << cone.getAxis() << "), (Texture: " << cone.getTexture() << "))";
}

// Constructors
RayTracer::Cone::Cone()
{
    this->_center = RayTracer::Math::Point3D();
    this->_radius = 0;
    this->_rotation = 0;
    this->_axis = Math::Axis::NONE;
    this->_material = "";
    this->_texture = "";
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Cone::Cone(Color color, double radius, double rotation, Math::Point3D center, Math::Axis axis, std::string material, std::string texture)
{
    this->_color = color;
    this->_center = center;
    this->_radius = radius;
    this->_rotation = rotation;
    this->_center = center;
    this->_axis = axis;
    this->_material = material;
    this->_texture = texture;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Cone::Cone(const Cone &cone)
{
    this->setColor(cone.getColor());
    this->setCenter(cone.getCenter());
    this->setRadius(cone.getRadius());
    this->setRotation(cone.getRotation());
    this->setAxis(cone.getAxis());
    this->setMaterial(cone.getMaterial());
    this->setTexture(cone.getTexture());
}

RayTracer::Cone::Cone(Cone &&cone)
{
    this->setColor(cone.getColor());
    this->setCenter(cone.getCenter());
    this->setRadius(cone.getRadius());
    this->setRotation(cone.getRotation());
    this->setAxis(cone.getAxis());
    this->setMaterial(cone.getMaterial());
    this->setTexture(cone.getTexture());
}

// Destructors
RayTracer::Cone::~Cone()
{
}

// Operators
RayTracer::Cone &RayTracer::Cone::operator=(const Cone &cone)
{
    this->setColor(cone.getColor());
    this->setCenter(cone.getCenter());
    this->setRadius(cone.getRadius());
    this->setRotation(cone.getRotation());
    this->setAxis(cone.getAxis());
    this->setMaterial(cone.getMaterial());
    this->setTexture(cone.getTexture());
    return *this;
}

RayTracer::Cone &RayTracer::Cone::operator=(Cone &&cone)
{
    this->setColor(cone.getColor());
    this->setCenter(cone.getCenter());
    this->setRadius(cone.getRadius());
    this->setRotation(cone.getRotation());
    this->setAxis(cone.getAxis());
    this->setMaterial(cone.getMaterial());
    this->setTexture(cone.getTexture());
    return *this;
}

bool RayTracer::Cone::operator==(const Cone &obj) const
{
    return this->getRotation() == obj.getRotation() && this->getAxis() == obj.getAxis() && this->getColor() == obj.getColor() && this->getMaterial() == obj.getMaterial() && this->getCenter() == obj.getCenter() && this->getTexture() == obj.getTexture();
}

bool RayTracer::Cone::operator!=(const Cone &obj) const
{
    return this->getRotation() != obj.getRotation() || this->getAxis() != obj.getAxis() || this->getColor() != obj.getColor() || this->getMaterial() != obj.getMaterial() || this->getCenter() != obj.getCenter() || this->getTexture() != obj.getTexture();
}

// Getters
RayTracer::Math::Point3D RayTracer::Cone::getCenter(void) const
{
    return this->_center;
}

double RayTracer::Cone::getRadius(void) const
{
    return this->_radius;
}


RayTracer::Color RayTracer::Cone::getColor(void) const
{
    return this->_color;
}

std::string RayTracer::Cone::getType(void) const
{
    return "Cone";
}

double RayTracer::Cone::getRotation(void) const
{
    return this->_rotation;
}

RayTracer::Math::Axis RayTracer::Cone::getAxis(void) const
{
    return this->_axis;
}

std::string RayTracer::Cone::getMaterial(void) const
{
    return this->_material;
}

std::string RayTracer::Cone::getTexture(void) const
{
    return this->_texture;
}

// Setters
void RayTracer::Cone::setCenter(Math::Point3D center)
{
    this->_center = center;
}

void RayTracer::Cone::setRadius(double radius)
{
    this->_radius = radius;
}

void RayTracer::Cone::setColor(Color color)
{
    this->_color = color;
}

void RayTracer::Cone::setRotation(const double &rotation)
{
    this->_rotation = rotation;
}

void RayTracer::Cone::setAxis(const Math::Axis &axis)
{
    this->_axis = axis;
}

void RayTracer::Cone::setMaterial(const std::string &material)
{
    this->_material = material;
}

void RayTracer::Cone::setTexture(const std::string &texture)
{
    this->_texture = texture;
}

// Methods
RayTracer::Math::Vector3D RayTracer::Cone::normalAt(const RayTracer::Math::Point3D &point) const
{
    Math::Vector3D localPoint = point - this->_center;

    double x = localPoint.getX();
    double y = localPoint.getY();
    double z = localPoint.getZ();

    double k = this->_radius / 1.0;
    double k2 = k * k;

    Math::Vector3D normal(x, y, k2 * z);
    return normal.normalized();
}

double RayTracer::Cone::getHitDistance(const RayTracer::Ray &ray) const
{
    RayTracer::Math::Vector3D dir = ray.getDirection().normalized();
    RayTracer::Math::Vector3D origin = ray.getOrigin() - this->_center;

    
    double dx = dir.getX();
    double dy = dir.getY();
    double dz = dir.getZ();
    double ox = origin.getX();
    double oy = origin.getY();
    double oz = origin.getZ();

    double k = this->_radius / 1.0;
    double k2 = k * k;

    double a = dx*dx + dy*dy - k2 * dz*dz;
    double b = 2*(ox*dx + oy*dy - k2 * oz*dz);
    double c = ox*ox + oy*oy - k2 * oz*oz;

    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0)
        return INFINITY;

    std::vector<double> roots = RayTracer::Math::Equation::solveQuadratic(a, b, c);

    for (double t : roots) {
        if (t > EPSILON)
                return t;
    }
    return INFINITY;
}

void RayTracer::Cone::rotation(void)
{
    std::cout << this->getCenter().getX() << " " << this->getCenter().getY() << " " << this->getCenter().getZ() << std::endl;
    this->setCenter(this->getCenter().rotation(this->_rotation, this->getCenter(), this->getAxis()));
    std::cout << this->getCenter().getX() << " " << this->getCenter().getY() << " " << this->getCenter().getZ() << std::endl;
}

void RayTracer::Cone::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

std::pair<double, double> RayTracer::Cone::getUV(Math::Point3D &point) const
{
    Math::Vector3D dp = point - this->_center;
    double angle = std::atan2(dp.getY(), dp.getX());
    double u = (angle + M_PI) / (2.0 * M_PI);

    double v = std::fabs(dp.getZ()) / 1.0;

    return {u, fmod(v, 1.0)};
}

// Attributes
void RayTracer::Cone::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setCenter(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("radius", [&](Parsing::Object value) {this->setRadius(static_cast<double>(value));});
    this->_setter.registerAttribute("rotation", [&](Parsing::Object value) {this->setRotation(static_cast<double>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
    this->_setter.registerAttribute("texture", [&](Parsing::Object value) {this->setTexture(static_cast<std::string>(value));});
    this->_setter.registerAttribute("axis", [&](Parsing::Object value) {this->setAxis(static_cast<Math::Axis>(value));});
}

bool RayTracer::Cone::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
