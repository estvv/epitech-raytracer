/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Plane.cpp
*/

// Headers
#include "Plane.hpp"

// Libraries
#include <memory>

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IPrimitives> createPrimitive(void)
    {
        return std::make_shared<RayTracer::Plane>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Plane &plane)
{
    return os << "(Plane: (Color: " << plane.getColor() << "), (Axis: " << plane.getAxis() << "), (Position: " << plane.getPosition() << "), (Material: " << plane.getMaterial() << "), (Texture: " << plane.getTexture() << "), (Scale: " << plane.getScale() << "))";
}

// Constructors
RayTracer::Plane::Plane()
{
    this->_color = RayTracer::Color();
    this->_axis = RayTracer::Math::NONE;
    this->_position = 0;
    this->_material = "";
    this->_texture = "";
    this->_scale = 2.0;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Plane::Plane(Color color, RayTracer::Math::Axis axis, double position, double scale, std::string material, std::string texture)
{
    this->_color = color;
    this->_axis = axis;
    this->_position = position;
    this->_material = material;
    this->_texture = texture;
    this->_scale = scale;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Plane::Plane(const Plane &plane)
{
    this->setColor(plane.getColor());
    this->setAxis(plane.getAxis());
    this->setPosition(plane.getPosition());
    this->setTexture(plane.getTexture());
    this->setScale(plane.getScale());
    this->setMaterial(plane.getMaterial());
}

RayTracer::Plane::Plane(Plane &&plane)
{
    this->setColor(plane.getColor());
    this->setAxis(plane.getAxis());
    this->setPosition(plane.getPosition());
    this->setTexture(plane.getTexture());
    this->setScale(plane.getScale());
    this->setMaterial(plane.getMaterial());
}

// Destructors
RayTracer::Plane::~Plane()
{
}

// Operators
RayTracer::Plane &RayTracer::Plane::operator=(const Plane &plane)
{
    this->setColor(plane.getColor());
    this->setAxis(plane.getAxis());
    this->setPosition(plane.getPosition());
    this->setTexture(plane.getTexture());
    this->setMaterial(plane.getMaterial());
    this->setScale(plane.getScale());
    return *this;
}

RayTracer::Plane &RayTracer::Plane::operator=(Plane &&plane)
{
    this->setColor(plane.getColor());
    this->setAxis(plane.getAxis());
    this->setPosition(plane.getPosition());
    this->setTexture(plane.getTexture());
    this->setMaterial(plane.getMaterial());
    this->setScale(plane.getScale());
    return *this;
}

bool RayTracer::Plane::operator==(const Plane &plane) const
{
    return this->getAxis() == plane.getAxis() && this->getColor() == plane.getColor() && this->getMaterial() == plane.getMaterial() && this->getPosition() == plane.getPosition() && this->getTexture() == plane.getTexture() && this->getScale() == plane.getScale();
}

bool RayTracer::Plane::operator!=(const Plane &plane) const
{
    return this->getAxis() != plane.getAxis() || this->getColor() != plane.getColor() || this->getMaterial() != plane.getMaterial() || this->getPosition() != plane.getPosition() || this->getTexture() != plane.getTexture() || this->getScale() != plane.getScale();
}

// Getters
RayTracer::Color RayTracer::Plane::getColor(void) const
{
    return this->_color;
}


RayTracer::Math::Axis RayTracer::Plane::getAxis(void) const
{
    return this->_axis;
}

double RayTracer::Plane::getPosition(void) const
{
    return this->_position;
}

std::string RayTracer::Plane::getType(void) const
{
    return "Plane";
}

std::string RayTracer::Plane::getMaterial(void) const
{
    return this->_material;
}

std::string RayTracer::Plane::getTexture(void) const
{
    return this->_texture;
}

double RayTracer::Plane::getScale(void) const
{
    return this->_scale;
}

// Setters
void RayTracer::Plane::setColor(const RayTracer::Color &color)
{
    this->_color = color;
}

void RayTracer::Plane::setAxis(const RayTracer::Math::Axis &axis)
{
    this->_axis = axis;
}

void RayTracer::Plane::setPosition(double position)
{
    this->_position = position;
}

void RayTracer::Plane::setRotation(const RayTracer::Math::Vector3D rotation)
{
    this->_rotationMatrix = Math::RotationMatrix(rotation);
}

void RayTracer::Plane::setMaterial(const std::string &material)
{
    this->_material = material;
}

void RayTracer::Plane::setTexture(const std::string &texture)
{
    this->_texture = texture;
}
void RayTracer::Plane::setScale(double scale)
{
    this->_scale = scale;
}

// Methods
void RayTracer::Plane::scaling(void)
{
}

RayTracer::Math::Vector3D RayTracer::Plane::normalAt(const RayTracer::Math::Point3D & /* point */) const
{
    RayTracer::Math::Vector3D localNormal;

    switch (this->_axis) {
        case RayTracer::Math::Axis::Z:
            localNormal = {0, 0, 1};
            break;
        case RayTracer::Math::Axis::Y:
            localNormal = {0, -1, 0};
            break;
        case RayTracer::Math::Axis::X:
            localNormal = {1, 0, 0};
            break;
        default:
            // Optional: handle invalid axis more gracefully
            return {0, 0, 1};  // Safe fallback
    }

    // Transform the normal using the inverse of the rotation matrix
    RayTracer::Math::Vector3D worldNormal = this->_rotationMatrix.applyMatrix(localNormal);

    // Optional: normalize the result to ensure it's a unit vector
    return worldNormal.normalized();
}

double RayTracer::Plane::getHitDistance(const RayTracer::Ray &ray) const
{
    RayTracer::Ray localRay = {this->_rotationMatrix.applyInvertedMatrix(ray.getOrigin()), this->_rotationMatrix.applyInvertedMatrix(ray.getDirection())};
    if (this->_axis == RayTracer::Math::Axis::NONE)
        return INFINITY;

    if (this->_axis == RayTracer::Math::Axis::Z) {
        double dz = localRay.getDirection().getZ();
        if (std::abs(dz) < 1e-6)
            return INFINITY;
        double t = (this->_position - localRay.getOrigin().getZ()) / dz;
        if (t < 0)
            return INFINITY;
        return t;
    }

    if (this->_axis == RayTracer::Math::Axis::Y) {
        double dy = localRay.getDirection().getY();
        if (std::abs(dy) < 1e-6)
            return INFINITY;
        double t = (this->_position - localRay.getOrigin().getY()) / dy;
        if (t < 0)
            return INFINITY;
        return t;
    }

    if (this->_axis == RayTracer::Math::Axis::X) {
        double dx = localRay.getDirection().getX();
        if (std::abs(dx) < 1e-6)
            return INFINITY;
        double t = (this->_position - localRay.getOrigin().getX()) / dx;
        if (t < 0)
            return INFINITY;
        return t;
    }

    return INFINITY;
}

RayTracer::Math::RotationMatrix RayTracer::Plane::getMatrix(void) {return Math::RotationMatrix();}

void RayTracer::Plane::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

std::pair<double, double> RayTracer::Plane::getUV(Math::Point3D &point) const
{
    double u = 0.0;
    double v = 0.0;

    switch (this->_axis) {
        case Math::Axis::Z:
            u = (point.getX() + this->_scale / 2.0) / this->_scale;
            v = (point.getY() + this->_scale / 2.0) / this->_scale;
            break;
        case Math::Axis::Y:
            u = (point.getX() + this->_scale / 2.0) / this->_scale;
            v = (point.getZ() + this->_scale / 2.0) / this->_scale;
            break;
        case Math::Axis::X:
            u = (point.getY() + this->_scale / 2.0) / this->_scale;
            v = (point.getZ() + this->_scale / 2.0) / this->_scale;
            break;
        default:
            return {0.0, 0.0};
    }

    u = std::fmod(u, 1.0);
    v = std::fmod(v, 1.0);

    if (u < 0.0) u += 1.0;
    if (v < 0.0) v += 1.0;

    return {u, v};
}

// Attributes
void RayTracer::Plane::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("axis", [&](Parsing::Object value) {this->setAxis(static_cast<Math::Axis>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setPosition(static_cast<double>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
    this->_setter.registerAttribute("texture", [&](Parsing::Object value) {this->setTexture(static_cast<std::string>(value));});
    this->_setter.registerAttribute("scale", [&](Parsing::Object value) {this->setScale(static_cast<double>(value));});
    this->_setter.registerAttribute("rotation", [&](Parsing::Object value) {this->setRotation(static_cast<Math::Vector3D>(value));});
}

bool RayTracer::Plane::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
