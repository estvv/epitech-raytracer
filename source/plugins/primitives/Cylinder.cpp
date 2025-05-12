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
    return os << "(Cylinder: (Color: " << cylinder.getColor() << "), (Radius: " << cylinder.getRadius() << "), (Height: " << cylinder.getHeight() << "), (Center: " << cylinder.getCenter() << "(Material: " << cylinder.getMaterial() << "))";
}

// Constructors
RayTracer::Cylinder::Cylinder()
{
    this->_color = RayTracer::Color();
    this->_radius = 0;
    this->_height = 0;
    this->_center = RayTracer::Math::Point3D();
    this->_rotation = 0.0;
    this->_axis = Math::Axis::NONE;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Cylinder::Cylinder(Color color, double radius, double height, RayTracer::Math::Point3D center, std::string material)
{
    this->_color = color;
    this->_radius = radius;
    this->_height = height;
    this->_center = center;
    this->_material = material;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Cylinder::Cylinder(const Cylinder &cylinder)
{
    this->setCenter(cylinder.getCenter());
    this->setColor(cylinder.getColor());
    this->setHeight(cylinder.getHeight());
    this->setRadius(cylinder.getRadius());
    this->setRotation(cylinder.getRotation());
    this->setAxis(cylinder.getAxis());
}

RayTracer::Cylinder::Cylinder(Cylinder &&cylinder)
{
    this->setCenter(cylinder.getCenter());
    this->setColor(cylinder.getColor());
    this->setHeight(cylinder.getHeight());
    this->setRadius(cylinder.getRadius());
    this->setRotation(cylinder.getRotation());
    this->setAxis(cylinder.getAxis());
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
    this->setHeight(cylinder.getHeight());
    this->setRadius(cylinder.getRadius());
    this->setRotation(cylinder.getRotation());
    this->setAxis(cylinder.getAxis());
    return *this;
}

RayTracer::Cylinder &RayTracer::Cylinder::operator=(Cylinder &&cylinder)
{
    this->setCenter(cylinder.getCenter());
    this->setColor(cylinder.getColor());
    this->setHeight(cylinder.getHeight());
    this->setRadius(cylinder.getRadius());
    this->setRotation(cylinder.getRotation());
    this->setAxis(cylinder.getAxis());
    return *this;
}

bool RayTracer::Cylinder::operator==(const Cylinder &cylinder) const
{
    return this->getCenter() == cylinder.getCenter() && this->getColor() == cylinder.getColor() && this->getHeight() == cylinder.getHeight() && this->getRadius() == cylinder.getRadius();
}

bool RayTracer::Cylinder::operator!=(const Cylinder &cylinder) const
{
    return !(*this == cylinder);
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

double RayTracer::Cylinder::getHeight(void) const
{
    return this->_height;
}

RayTracer::Color RayTracer::Cylinder::getColor(void) const
{
    return this->_color;
}

std::string RayTracer::Cylinder::getType(void) const
{
    return "Cylinder";
}

double RayTracer::Cylinder::getRotation(void) const
{
    return this->_rotation;
}

RayTracer::Math::Axis RayTracer::Cylinder::getAxis(void) const
{
    return this->_axis;
}

std::string RayTracer::Cylinder::getMaterial(void) const
{
    return this->_material;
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

void RayTracer::Cylinder::setHeight(double height)
{
    this->_height = height;
}

void RayTracer::Cylinder::setCenter(const Math::Point3D &center)
{
    this->_center = center;
}

void RayTracer::Cylinder::setRotation(const double &rotation)
{
    this->_rotation = rotation;
}

void RayTracer::Cylinder::setAxis(const Math::Axis &axis)
{
    this->_axis = axis;
}

void RayTracer::Cylinder::setMaterial(const std::string &material)
{
    this->_material = material;
}

// Methods
RayTracer::Math::Vector3D RayTracer::Cylinder::normalAt(const RayTracer::Math::Point3D &point) const
{
    return (point - this->_center).normalized();
}

double RayTracer::Cylinder::getHitDistance(const RayTracer::Ray &ray) const
{
    RayTracer::Math::Vector3D oc = ray.getOrigin() - this->getCenter();
    RayTracer::Math::Vector3D d = ray.getDirection();
    double a = d.getX() * d.getX() + d.getY() * d.getY();
    double b = 2 * (oc.getX() * d.getX() + oc.getY() * d.getY());
    double c = oc.getX() * oc.getX() + oc.getY() * oc.getY() - this->_radius * this->_radius;

    double discriminant = b * b - 4 * a * c;
    double z0 = this->_center.getZ() - (this->_height / 2);
    double z1 = this->_center.getZ() + (this->_height / 2);

    // --- Check side hits
    if (discriminant >= 0) {
        double sqrt_disc = std::sqrt(discriminant);
        double t0 = (-b - sqrt_disc) / (2 * a);
        double t1 = (-b + sqrt_disc) / (2 * a);

        for (double t : {t0, t1}) {
            if (t < 0) continue;
            double z = ray.getOrigin().getZ() + t * d.getZ();
            if (z >= z0 && z <= z1)
                return t;
        }
    }

    // --- Check bottom cap
    if (std::abs(d.getZ()) > 1e-6) { // avoid division by 0
        double t_cap = (z0 - ray.getOrigin().getZ()) / d.getZ();
        if (t_cap >= 0) {
            double x = ray.getOrigin().getX() + t_cap * d.getX();
            double y = ray.getOrigin().getY() + t_cap * d.getY();
            double dx = x - this->_center.getX();
            double dy = y - this->_center.getY();
            if ((dx * dx + dy * dy) <= this->_radius * this->_radius)
                return t_cap;
        }
    }

    // --- Check top cap
    if (std::abs(d.getY()) > 1e-6) {
        double t_cap = (z1 - ray.getOrigin().getZ()) / d.getZ();
        if (t_cap >= 0) {
            double x = ray.getOrigin().getX() + t_cap * d.getX();
            double y = ray.getOrigin().getY() + t_cap * d.getY();
            double dx = x - this->_center.getX();
            double dy = y - this-> _center.getY();
            if ((dx * dx + dy * dy) <= this->_radius * this->_radius)
                return t_cap;
        }
    }

    return INFINITY;
}

void RayTracer::Cylinder::rotation(void)
{
    std::cout << this->getCenter().getX() << " " << this->getCenter().getY() << " " << this->getCenter().getZ() << std::endl;
    this->setCenter(this->getCenter().rotation(this->_rotation, this->getCenter(), this->getAxis()));
    std::cout << this->getCenter().getX() << " " << this->getCenter().getY() << " " << this->getCenter().getZ() << std::endl;
}

void RayTracer::Cylinder::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

// Attributes
void RayTracer::Cylinder::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setCenter(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("radius", [&](Parsing::Object value) {this->setRadius(static_cast<double>(value));});
    this->_setter.registerAttribute("height", [&](Parsing::Object value) {this->setHeight(static_cast<double>(value));});
    this->_setter.registerAttribute("rotation", [&](Parsing::Object value) {this->setRotation(static_cast<double>(value));});
    this->_setter.registerAttribute("axis", [&](Parsing::Object value) {this->setAxis(static_cast<Math::Axis>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
}

bool RayTracer::Cylinder::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
