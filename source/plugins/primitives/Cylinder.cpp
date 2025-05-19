/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder
*/

// Headers
#include "Cylinder.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IPrimitives> createPrimitive(void)
    {
        return std::make_shared<RayTracer::Cylinder>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Cylinder &cylinder)
{
    return os << "(Cylinder: (Color: " << cylinder.getColor() << "), (Radius: " << cylinder.getRadius() << "), (Center: " << cylinder.getCenter() << "), (Material: " << cylinder.getMaterial() << "), (Texture: " << cylinder.getTexture() << "))";
}

// Constructors
RayTracer::Cylinder::Cylinder()
{
    this->_color = RayTracer::Color();
    this->_radius = 0;
    this->_center = RayTracer::Math::Point3D();
    this->_axis = Math::Axis::NONE;
    this->_material = "";
    this->_texture = "";
    this->_scale = 0;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Cylinder::Cylinder(Color color, double radius, RayTracer::Math::Point3D center, std::string material, std::string texture, double scale)
{
    this->_color = color;
    this->_radius = radius;
    this->_center = center;
    this->_material = material;
    this->_texture = texture;
    this->_scale = scale;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Cylinder::Cylinder(const Cylinder &cylinder)
{
    this->setCenter(cylinder.getCenter());
    this->setColor(cylinder.getColor());
    this->setRadius(cylinder.getRadius());
    this->setAxis(cylinder.getAxis());
    this->setMaterial(cylinder.getMaterial());
    this->setTexture(cylinder.getTexture());
}

RayTracer::Cylinder::Cylinder(Cylinder &&cylinder)
{
    this->setCenter(cylinder.getCenter());
    this->setColor(cylinder.getColor());
    this->setRadius(cylinder.getRadius());
    this->setAxis(cylinder.getAxis());
    this->setMaterial(cylinder.getMaterial());
    this->setTexture(cylinder.getTexture());
}

// Destructors
RayTracer::Cylinder::~Cylinder()
{
}

// Operators
RayTracer::Cylinder &RayTracer::Cylinder::operator=(const Cylinder &cylinder)
{
    this->setCenter(cylinder.getCenter());
    this->setColor(cylinder.getColor());
    this->setRadius(cylinder.getRadius());
    this->setAxis(cylinder.getAxis());
    this->setMaterial(cylinder.getMaterial());
    this->setTexture(cylinder.getTexture());
    return *this;
}

RayTracer::Cylinder &RayTracer::Cylinder::operator=(Cylinder &&cylinder)
{
    this->setCenter(cylinder.getCenter());
    this->setColor(cylinder.getColor());
    this->setRadius(cylinder.getRadius());
    this->setAxis(cylinder.getAxis());
    this->setMaterial(cylinder.getMaterial());
    this->setTexture(cylinder.getTexture());
    return *this;
}

bool RayTracer::Cylinder::operator==(const Cylinder &obj) const
{
    return this->getAxis() == obj.getAxis() && this->getColor() == obj.getColor() && this->getMaterial() == obj.getMaterial() && this->getCenter() == obj.getCenter() && this->getTexture() == obj.getTexture();
}

bool RayTracer::Cylinder::operator!=(const Cylinder &obj) const
{
    return this->getAxis() != obj.getAxis() || this->getColor() != obj.getColor() || this->getMaterial() != obj.getMaterial() || this->getCenter() != obj.getCenter() || this->getTexture() != obj.getTexture();
}

// Getters
RayTracer::Math::Point3D RayTracer::Cylinder::getCenter(void) const
{
    return this->_center;
}

double RayTracer::Cylinder::getRadius(void) const
{
    return this->_radius;
}

RayTracer::Color RayTracer::Cylinder::getColor(void) const
{
    return this->_color;
}

std::string RayTracer::Cylinder::getType(void) const
{
    return "Cylinder";
}

RayTracer::Math::Axis RayTracer::Cylinder::getAxis(void) const
{
    return this->_axis;
}

std::string RayTracer::Cylinder::getMaterial(void) const
{
    return this->_material;
}

std::string RayTracer::Cylinder::getTexture(void) const
{
    return this->_texture;
}

// Setters
void RayTracer::Cylinder::setColor(const Color &color)
{
    this->_color = color;
}

void RayTracer::Cylinder::setRadius(double radius)
{
    this->_radius = radius;
}

void RayTracer::Cylinder::setCenter(const Math::Point3D &center)
{
    this->_center = center;
}

void RayTracer::Cylinder::setRotation(const Math::Vector3D rotation)
{
    this->_rotationMatrix = Math::RotationMatrix(rotation);
}

void RayTracer::Cylinder::setAxis(const Math::Axis &axis)
{
    this->_axis = axis;
}

void RayTracer::Cylinder::setMaterial(const std::string &material)
{
    this->_material = material;
}

void RayTracer::Cylinder::setTexture(const std::string &texture)
{
    this->_texture = texture;
}

void RayTracer::Cylinder::setScale(double scale)
{
    this->_scale = scale;
}

// Methods
void RayTracer::Cylinder::scaling(void)
{
    this->_radius *= this->_scale;
}

RayTracer::Math::Vector3D RayTracer::Cylinder::normalAt(const RayTracer::Math::Point3D &point) const
{
    return (point - this->_center).normalized();
}

double RayTracer::Cylinder::getHitDistance(const RayTracer::Ray &ray) const
{
    RayTracer::Ray localRay = {this->_rotationMatrix.applyInvertedMatrix(ray.getOrigin()), this->_rotationMatrix.applyInvertedMatrix(ray.getDirection())};
    RayTracer::Math::Vector3D dir = localRay.getDirection().normalized();
    RayTracer::Math::Vector3D origin = localRay.getOrigin() - this->_rotationMatrix.applyInvertedMatrix(this->_center);

    RayTracer::Math::Vector3D oc = localRay.getOrigin() - this->getCenter();
    RayTracer::Math::Vector3D d = localRay.getDirection();
    double a = d.getX() * d.getX() + d.getY() * d.getY();
    double b = 2 * (oc.getX() * d.getX() + oc.getY() * d.getY());
    double c = oc.getX() * oc.getX() + oc.getY() * oc.getY() - this->_radius * this->_radius;

    double discriminant = b * b - 4 * a * c;

    // --- Check side hits
    if (discriminant >= 0) {
        double sqrt_disc = std::sqrt(discriminant);
        double t0 = (-b - sqrt_disc) / (2 * a);
        double t1 = (-b + sqrt_disc) / (2 * a);

        for (double t : {t0, t1}) {
            if (t > 0)
                return t;
        }
    }

    return INFINITY;
}

RayTracer::Math::RotationMatrix RayTracer::Cylinder::getMatrix(void)
{
    return Math::RotationMatrix();
}

void RayTracer::Cylinder::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

std::pair<double, double> RayTracer::Cylinder::getUV(Math::Point3D &point) const
{
    Math::Vector3D dp = this->_rotationMatrix.applyInvertedMatrix(point) - this->_rotationMatrix.applyInvertedMatrix(this->_center);

    double u = 0.5 + atan2(dp.getY(), dp.getX()) / (2 * M_PI);
    double v = 0.5 + dp.getZ() * 0.1;

    return {u, v};
}

// Attributes
void RayTracer::Cylinder::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setCenter(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("radius", [&](Parsing::Object value) {this->setRadius(static_cast<double>(value));});
    this->_setter.registerAttribute("rotation", [&](Parsing::Object value) {this->setRotation(static_cast<Math::Vector3D>(value));});
    this->_setter.registerAttribute("axis", [&](Parsing::Object value) {this->setAxis(static_cast<Math::Axis>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
    this->_setter.registerAttribute("texture", [&](Parsing::Object value) {this->setTexture(static_cast<std::string>(value));});
}

bool RayTracer::Cylinder::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
