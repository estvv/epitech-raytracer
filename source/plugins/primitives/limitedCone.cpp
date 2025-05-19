/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** limitedCone
*/

// Libraries
#include <memory>
#include <string>
#include <functional>

// Headers
#include "limitedCone.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IPrimitives> createPrimitive(void)
    {
        return std::make_shared<RayTracer::limitedCone>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::limitedCone &cone)
{
    return os << "(limited Cone: (Color: " << cone.getColor() << "), (Center: " << cone.getCenter() << "), (Radius: " << cone.getRadius() << "), (Height: " << cone.getHeight() << "), (Axis: " << cone.getAxis() << "), (Texture: " << cone.getTexture() << "))";
}

// Constructors
RayTracer::limitedCone::limitedCone()
{
    this->_center = RayTracer::Math::Point3D();
    this->_radius = 0;
    this->_height = 0;
    this->_rotation = 0;
    this->_axis = Math::Axis::NONE;
    this->_material = "";
    this->_texture = "";
    this->_scale = 0;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::limitedCone::limitedCone(Color color, double radius, double height, double rotation, Math::Point3D center, Math::Axis axis, std::string material, std::string texture, double scale)
{
    this->_color = color;
    this->_center = center;
    this->_radius = radius;
    this->_height = height;
    this->_rotation = rotation;
    this->_center = center;
    this->_axis = axis;
    this->_material = material;
    this->_texture = texture;
    this->_scale = scale;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::limitedCone::limitedCone(const limitedCone &cone)
{
    this->setColor(cone.getColor());
    this->setCenter(cone.getCenter());
    this->setRadius(cone.getRadius());
    this->setHeight(cone.getHeight());
    this->setAxis(cone.getAxis());
    this->setMaterial(cone.getMaterial());
    this->setTexture(cone.getTexture());
}

RayTracer::limitedCone::limitedCone(limitedCone &&cone)
{
    this->setColor(cone.getColor());
    this->setCenter(cone.getCenter());
    this->setRadius(cone.getRadius());
    this->setHeight(cone.getHeight());
    this->setAxis(cone.getAxis());
    this->setMaterial(cone.getMaterial());
    this->setTexture(cone.getTexture());
}

// Destructors
RayTracer::limitedCone::~limitedCone()
{
}

// Operators
RayTracer::limitedCone &RayTracer::limitedCone::operator=(const limitedCone &cone)
{
    this->setColor(cone.getColor());
    this->setCenter(cone.getCenter());
    this->setRadius(cone.getRadius());
    this->setHeight(cone.getHeight());
    this->setAxis(cone.getAxis());
    this->setMaterial(cone.getMaterial());
    this->setTexture(cone.getTexture());
    return *this;
}

RayTracer::limitedCone &RayTracer::limitedCone::operator=(limitedCone &&cone)
{
    this->setColor(cone.getColor());
    this->setCenter(cone.getCenter());
    this->setRadius(cone.getRadius());
    this->setHeight(cone.getHeight());
    this->setAxis(cone.getAxis());
    this->setMaterial(cone.getMaterial());
    this->setTexture(cone.getTexture());
    return *this;
}

bool RayTracer::limitedCone::operator==(const limitedCone &obj) const
{
    return this->getAxis() == obj.getAxis() && this->getColor() == obj.getColor() && this->getMaterial() == obj.getMaterial() && this->getCenter() == obj.getCenter() && this->getTexture() == obj.getTexture();
}

bool RayTracer::limitedCone::operator!=(const limitedCone &obj) const
{
    return this->getAxis() != obj.getAxis() || this->getColor() != obj.getColor() || this->getMaterial() != obj.getMaterial() || this->getCenter() != obj.getCenter() || this->getTexture() != obj.getTexture();
}

// Getters
RayTracer::Math::Point3D RayTracer::limitedCone::getCenter(void) const
{
    return this->_center;
}

double RayTracer::limitedCone::getRadius(void) const
{
    return this->_radius;
}

double RayTracer::limitedCone::getHeight(void) const
{
    return this->_height;
}

RayTracer::Color RayTracer::limitedCone::getColor(void) const
{
    return this->_color;
}

std::string RayTracer::limitedCone::getType(void) const
{
    return "limitedCone";
}

RayTracer::Math::Axis RayTracer::limitedCone::getAxis(void) const
{
    return this->_axis;
}

std::string RayTracer::limitedCone::getMaterial(void) const
{
    return this->_material;
}

std::string RayTracer::limitedCone::getTexture(void) const
{
    return this->_texture;
}

// Setters
void RayTracer::limitedCone::setCenter(Math::Point3D center)
{
    this->_center = center;
}

void RayTracer::limitedCone::setRadius(double radius)
{
    this->_radius = radius;
}

void RayTracer::limitedCone::setHeight(double height)
{
    this->_height = height;
}

void RayTracer::limitedCone::setColor(Color color)
{
    this->_color = color;
}

void RayTracer::limitedCone::setRotation(const Math::Vector3D rotation)
{
    this->_rotationMatrix = Math::RotationMatrix(rotation);
}

void RayTracer::limitedCone::setAxis(const Math::Axis &axis)
{
    this->_axis = axis;
}

void RayTracer::limitedCone::setMaterial(const std::string &material)
{
    this->_material = material;
}

void RayTracer::limitedCone::setTexture(const std::string &texture)
{
    this->_texture = texture;
}

void RayTracer::limitedCone::setScale(double scale)
{
    this->_scale = scale;
}

// Methods
void RayTracer::limitedCone::scaling(void)
{
    this->_height *= this->_scale;
    this->_radius *= this->_scale;
}

RayTracer::Math::Vector3D RayTracer::limitedCone::normalAt(const RayTracer::Math::Point3D &point) const
{
    Math::Vector3D localPoint = this->_rotationMatrix.applyInvertedMatrix(point) -  this->_rotationMatrix.applyInvertedMatrix(this->_center);

    double x = localPoint.getX();
    double y = localPoint.getY();
    double z = localPoint.getZ();

    double k = this->_radius / this->_height;
    double k2 = k * k;

    Math::Vector3D normal(x, y, k2 * z);
    return this->_rotationMatrix.applyMatrix(normal).normalized();
}

double RayTracer::limitedCone::getHitDistance(const RayTracer::Ray &ray) const
{
    RayTracer::Ray localRay = {this->_rotationMatrix.applyInvertedMatrix(ray.getOrigin()), this->_rotationMatrix.applyInvertedMatrix(ray.getDirection())};
    RayTracer::Math::Vector3D dir = localRay.getDirection().normalized();
    RayTracer::Math::Vector3D origin = localRay.getOrigin() - this->_rotationMatrix.applyInvertedMatrix(this->_center);


    double dx = dir.getX();
    double dy = dir.getY();
    double dz = dir.getZ();
    double ox = origin.getX();
    double oy = origin.getY();
    double oz = origin.getZ();

    double k = this->_radius / this->_height;
    double k2 = k * k;

    double a = dx*dx + dy*dy - k2 * dz*dz;
    double b = 2*(ox*dx + oy*dy - k2 * oz*dz);
    double c = ox*ox + oy*oy - k2 * oz*oz;

    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0)
        return INFINITY;

    std::vector<double> roots = RayTracer::Math::Equation::solveQuadratic(a, b, c);
    double halfHeight = this->_height / 2.0;

    for (double t : roots) {
        if (t > EPSILON) {
            double z = oz + dz * t;
            if (z >= -halfHeight && z <= halfHeight) {
                return t;
            }
        }
    }
    return INFINITY;
}

RayTracer::Math::RotationMatrix RayTracer::limitedCone::getMatrix(void)
{
    return this->_rotationMatrix;
}

void RayTracer::limitedCone::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

std::pair<double, double> RayTracer::limitedCone::getUV(Math::Point3D &point) const
{
    Math::Vector3D dp = this->_rotationMatrix.applyInvertedMatrix(point) - this->_rotationMatrix.applyInvertedMatrix(this->_center);

    double halfHeight = this->_height / 2.0;

    if (std::abs(dp.getZ() + halfHeight) < 1e-6) {
        double u = 0.5 + dp.getX() / (2.0 * this->_radius);
        double v = 0.5 + dp.getY() / (2.0 * this->_radius);
        return {u, v};
    }

    double angle = std::atan2(dp.getY(), dp.getX());
    double u = (angle + M_PI) / (2.0 * M_PI);

    double v = dp.getZ() / this->_height + 0.5;

    return {u, v};
}

// Attributes
void RayTracer::limitedCone::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setCenter(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("radius", [&](Parsing::Object value) {this->setRadius(static_cast<double>(value));});
    this->_setter.registerAttribute("height", [&](Parsing::Object value) {this->setHeight(static_cast<double>(value));});
    this->_setter.registerAttribute("rotation", [&](Parsing::Object value) {this->setRotation(static_cast<Math::Vector3D>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
    this->_setter.registerAttribute("texture", [&](Parsing::Object value) {this->setTexture(static_cast<std::string>(value));});
    this->_setter.registerAttribute("axis", [&](Parsing::Object value) {this->setAxis(static_cast<Math::Axis>(value));});
    this->_setter.registerAttribute("scale", [&](Parsing::Object value) {this->setScale(static_cast<double>(value));});
}

bool RayTracer::limitedCone::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
