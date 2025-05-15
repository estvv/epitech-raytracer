/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Torus
*/

// Libraries
#include <memory>
#include <string>
#include <functional>

// Headers
#include "Torus.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IPrimitives> createPrimitive(void)
    {
        return std::make_shared<RayTracer::Torus>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Torus &torus)
{
    return os << "(Torus: (Color: " << torus.getColor() << "), (Center: " << torus.getCenter() << "), (Center Radius: " << torus.getCenterRadius() << "), (Extern Radius: " << torus.getExternRadius() << "), (Texture: " << torus.getTexture() << "))";
}

// Constructors
RayTracer::Torus::Torus()
{
    this->_center = RayTracer::Math::Point3D();
    this->_centerRadius = 0;
    this->_externRadius = 0;
    this->_material = "";
    this->_texture = "";
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Torus::Torus(Color color, double centerRadius, double externRadius, Math::Point3D center, std::string material, std::string texture)
{
    this->_color = color;
    this->_center = center;
    this->_centerRadius = centerRadius;
    this->_externRadius = externRadius;
    this->_material = material;
    this->_texture = texture;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Torus::Torus(const Torus &torus)
{
    this->setCenter(torus.getCenter());
    this->setCenterRadius(torus.getCenterRadius());
    this->setExternRadius(torus.getExternRadius());
    this->setColor(torus.getColor());
    this->setMaterial(torus.getMaterial());
    this->setTexture(torus.getTexture());
}

RayTracer::Torus::Torus(Torus &&torus)
{
    this->setCenter(torus.getCenter());
    this->setCenterRadius(torus.getCenterRadius());
    this->setExternRadius(torus.getExternRadius());
    this->setColor(torus.getColor());
    this->setMaterial(torus.getMaterial());
    this->setTexture(torus.getTexture());
}

// Destructors
RayTracer::Torus::~Torus()
{
}

// Operators
RayTracer::Torus &RayTracer::Torus::operator=(const Torus &torus)
{
    this->setCenter(torus.getCenter());
    this->setCenterRadius(torus.getCenterRadius());
    this->setExternRadius(torus.getExternRadius());
    this->setColor(torus.getColor());
    this->setMaterial(torus.getMaterial());
    this->setTexture(torus.getTexture());
    return *this;
}

RayTracer::Torus &RayTracer::Torus::operator=(Torus &&torus)
{
    this->setCenter(torus.getCenter());
    this->setCenterRadius(torus.getCenterRadius());
    this->setExternRadius(torus.getExternRadius());
    this->setColor(torus.getColor());
    this->setMaterial(torus.getMaterial());
    this->setTexture(torus.getTexture());
    return *this;
}

bool RayTracer::Torus::operator==(const Torus &obj) const
{
    return this->getAxis() == obj.getAxis() && this->getColor() == obj.getColor() && this->getMaterial() == obj.getMaterial() && this->getCenter() == obj.getCenter() && this->getTexture() == obj.getTexture();
}

bool RayTracer::Torus::operator!=(const Torus &obj) const
{
    return this->getAxis() != obj.getAxis() || this->getColor() != obj.getColor() || this->getMaterial() != obj.getMaterial() || this->getCenter() != obj.getCenter() || this->getTexture() != obj.getTexture();
}

// Getters
RayTracer::Math::Point3D RayTracer::Torus::getCenter(void) const
{
    return this->_center;
}

double RayTracer::Torus::getCenterRadius(void) const
{
    return this->_centerRadius;
}

double RayTracer::Torus::getExternRadius(void) const
{
    return this->_externRadius;
}

RayTracer::Color RayTracer::Torus::getColor(void) const
{
    return this->_color;
}

RayTracer::Math::Axis RayTracer::Torus::getAxis(void) const
{
    return this->_axis;
}

std::string RayTracer::Torus::getMaterial(void) const
{
    return this->_material;
}

std::string RayTracer::Torus::getType(void) const
{
    return "Torus";
}

std::string RayTracer::Torus::getTexture(void) const
{
    return this->_texture;
}

// Setters
void RayTracer::Torus::setCenter(Math::Point3D center)
{
    this->_center = center;
}

void RayTracer::Torus::setCenterRadius(double radius)
{
    this->_centerRadius = radius;
}

void RayTracer::Torus::setExternRadius(double radius)
{
    this->_externRadius = radius;
}

void RayTracer::Torus::setColor(Color color)
{
    this->_color = color;
}

void RayTracer::Torus::setAxis(Math::Axis axis)
{
    this->_axis = axis;
}

void RayTracer::Torus::setMaterial(const std::string &material)
{
    this->_material = material;
}

void RayTracer::Torus::setTexture(const std::string &texture)
{
    this->_texture = texture;
}

RayTracer::Math::Vector3D RayTracer::Torus::normalAt(const RayTracer::Math::Point3D &point) const
{
    // Convert point to torus local space
    Math::Vector3D p = point - this->_center;

    if (this->getAxis() == Math::X) {
        const double yz_dist = std::sqrt(std::pow(p.getY(),2) + std::pow(p.getZ(), 2));
        if (RayTracer::Math::Equation::isZero(yz_dist))
            return Math::Vector3D(p.getX(), 0, 0).normalized();
        const double scale = this->_centerRadius / yz_dist;
        Math::Vector3D ringcenter (0.0, p.getY() * scale, p.getZ() * scale);
        return (p - ringcenter).normalized();
    } else if (this->getAxis() == Math::Y) {
        const double xz_dist = std::sqrt(std::pow(p.getX(),2) + std::pow(p.getZ(), 2));
        if (RayTracer::Math::Equation::isZero(xz_dist)) {
            return Math::Vector3D(0, p.getY(), 0).normalized();
        }
        const double scale = this->_centerRadius / xz_dist;
        Math::Vector3D ringCenter(p.getX() * scale, 0.0, p.getZ() * scale);
        // Vector from ringCenter to point is the normal
        return (p - ringCenter).normalized();
    } else if (this->getAxis() == Math::Z){
        const double xy_dist = std::sqrt(std::pow(p.getY(),2) + std::pow(p.getY(), 2));
        if (RayTracer::Math::Equation::isZero(xy_dist)) {
            return Math::Vector3D(0, 0, p.getZ()).normalized();
        }
        const double scale = this->_centerRadius / xy_dist;
        Math::Vector3D ringCenter(p.getX() * scale, p.getY() * scale, 0);
        // Vector from ringCenter to point is the normal
        return (p - ringCenter).normalized();
    } else {
        return {0,0,0};
    }
}

double RayTracer::Torus::getHitDistance(const RayTracer::Ray &ray) const
{
// Ray components
    if (this->getAxis() == Math::Axis::NONE)
        return INFINITY;
    Math::Vector3D O = ray.getOrigin() - this->_center;
    Math::Vector3D D = ray.getDirection();

    // Constants
    double R = this->_centerRadius;
    double r = this->_externRadius;


    double sum_d_sq = D.dot(D);
    double sum_o_sq = O.dot(O);
    double dot_od = D.dot(O);

    double k = sum_o_sq + std::pow(R, 2) - std::pow(r, 2);
    double G, H, e;

    if (this->_axis == Math::Axis::X) {
        G = 4.0 * std::pow(R, 2) * (D.getY() * O.getY() + D.getZ() * O.getZ());
        H = 4.0 * std::pow(R, 2) * (std::pow(D.getY(), 2) + std::pow(D.getZ(), 2));
        e = k * k - 4.0 * R*R * (std::pow(O.getY(), 2) + std::pow(O.getZ(), 2));
    } else if (this->_axis == Math::Axis::Y) {
        G = 4.0 * std::pow(R, 2) * (D.getX() * O.getX() + D.getZ() * O.getZ());
        H = 4.0 * std::pow(R, 2) * (std::pow(D.getX(), 2) + std::pow(D.getZ(), 2));
        e = k * k - 4.0 * R*R * (std::pow(O.getX(), 2) + std::pow(O.getZ(), 2));
    } else {
        G = 4.0 * std::pow(R, 2) * (D.getX() * O.getX() + D.getY() * O.getY());
        H = 4.0 * std::pow(R, 2) * (std::pow(D.getX(), 2) + std::pow(D.getY(), 2));
        e = k * k - 4.0 * R*R * (std::pow(O.getX(), 2) + std::pow(O.getY(), 2));
    }

    // Final coefficients
    double a = sum_d_sq * sum_d_sq;
    double b = 4.0 * sum_d_sq * dot_od;
    double c = 2.0 * sum_d_sq * k + 4.0 * dot_od * dot_od - H;
    double d = 4.0 * dot_od * k - G;


    std::vector<double> roots = RayTracer::Math::Equation::solveQuartic(a, b, c, d, e);

    // Find smallest valid intersection
    double t = INFINITY;
    const double epsilon = 1e-4;
    for (double root : roots) {
        if (root > epsilon && root < t && std::isfinite(root)) {
            t = root;
        }
    }

    return std::isfinite(t) ? t : INFINITY;
}

std::pair<double, double> RayTracer::Torus::getUV(Math::Point3D &point) const
{
    if (this->_center.getX() == 0 && this->_center.getY() == 0 && this->_center.getZ() == 0)
        return {0.0, 0.0};

    Math::Vector3D p = point - this->_center;
    double u = 0.0;
    double v = 0.0;

    try {
        if (this->_axis == Math::Axis::X) {
            double phi = std::atan2(p.getZ(), p.getY());
            double r = std::sqrt(p.getY() * p.getY() + p.getZ() * p.getZ());
            double theta = std::atan2(p.getX(), r - this->_centerRadius);

            u = (phi + M_PI) / (2.0 * M_PI);
            v = (theta + M_PI) / (2.0 * M_PI);

        } else if (this->_axis == Math::Axis::Y) {
            double phi = std::atan2(p.getZ(), p.getX());
            double r = std::sqrt(p.getX() * p.getX() + p.getZ() * p.getZ());
            double theta = std::atan2(p.getY(), r - this->_centerRadius);

            u = (phi + M_PI) / (2.0 * M_PI);
            v = (theta + M_PI) / (2.0 * M_PI);

        } else if (this->_axis == Math::Axis::Z) {
            double phi = std::atan2(p.getY(), p.getX());
            double r = std::sqrt(p.getX() * p.getX() + p.getY() * p.getY());
            double theta = std::atan2(p.getZ(), r - this->_centerRadius);

            u = (phi + M_PI) / (2.0 * M_PI);
            v = (theta + M_PI) / (2.0 * M_PI);
        } else {
            Logger::error("Torus::getUV: Invalid axis!");
        }
    } catch (...) {
        Logger::error("Torus::getUV: Exception thrown!");
        return {0.0, 0.0};
    }

    return {u, v};
}

// Attributes
void RayTracer::Torus::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setCenter(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("center_radius", [&](Parsing::Object value) {this->setCenterRadius(static_cast<double>(value));});
    this->_setter.registerAttribute("extern_radius", [&](Parsing::Object value) {this->setExternRadius(static_cast<double>(value));});
    this->_setter.registerAttribute("axis", [&](Parsing::Object value) {this->setAxis(static_cast<Math::Axis>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
    this->_setter.registerAttribute("texture", [&](Parsing::Object value) {this->setTexture(static_cast<std::string>(value));});
}

void RayTracer::Torus::rotation(void) {}

void RayTracer::Torus::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}


bool RayTracer::Torus::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
