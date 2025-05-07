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
    return os << "(Torus: (Color: " << torus.getColor() << "), (Center: " << torus.getCenter() << "), (Center Radius: " << torus.getCenterRadius() << "), (Extern Radius: " << torus.getExternRadius() << "))";
}

// Constructors
RayTracer::Torus::Torus()
{
    this->_center = RayTracer::Math::Point3D();
    this->_centerRadius = 0;
    this->_externRadius = 0;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Torus::Torus(Color color, double centerRadius, double externRadius, Math::Point3D center)
{
    this->_color = color;
    this->_center = center;
    this->_centerRadius = centerRadius;
    this->_externRadius = externRadius;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Torus::Torus(const Torus &torus)
{
    this->setCenter(torus.getCenter());
    this->setCenterRadius(torus.getCenterRadius());
    this->setExternRadius(torus.getExternRadius());
    this->setColor(torus.getColor());
}

RayTracer::Torus::Torus(Torus &&torus)
{
    this->setCenter(torus.getCenter());
    this->setCenterRadius(torus.getCenterRadius());
    this->setExternRadius(torus.getExternRadius());
    this->setColor(torus.getColor());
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
    return *this;
}

RayTracer::Torus &RayTracer::Torus::operator=(Torus &&torus)
{
    this->setCenter(torus.getCenter());
    this->setCenterRadius(torus.getCenterRadius());
    this->setExternRadius(torus.getExternRadius());
    this->setColor(torus.getColor());
    return *this;
}

bool RayTracer::Torus::operator==(const Torus &torus) const
{
    return this->getCenter() == torus.getCenter() && this->getColor() == torus.getColor() && this->getCenterRadius() == torus.getCenterRadius() && this->getExternRadius() == torus.getExternRadius();
}

bool RayTracer::Torus::operator!=(const Torus &torus) const
{
    return this->getCenter() != torus.getCenter() || this->getColor() != torus.getColor() || this->getCenterRadius() != torus.getCenterRadius() || this->getExternRadius() != torus.getExternRadius();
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

std::string RayTracer::Torus::getType(void) const
{
    return "Torus";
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

// Methods
RayTracer::Math::Vector3D RayTracer::Torus::normalAt(const RayTracer::Math::Point3D &point) const
{
    RayTracer::Math::Vector3D p = point - this->_center;
    double len = std::sqrt(p.getX() * p.getX() + p.getZ() * p.getZ());
    
    if (isZero(len))
        return RayTracer::Math::Vector3D(0, 1, 0);
    RayTracer::Math::Vector3D ringCenter = RayTracer::Math::Vector3D(
        (p.getX() / len) * this->_externRadius,
        0,
        (p.getZ() / len) * this->_externRadius);
    
    return (p - ringCenter).normalized();
}

double RayTracer::Torus::getHitDistance(const RayTracer::Ray &ray) const
{
    RayTracer::Math::Vector3D O = ray.getOrigin() - this->_center;
    RayTracer::Math::Vector3D Direction = ray.getDirection();
    
        // Set constants
        double R = this->_externRadius;
        double r = this->_centerRadius;
    
        // Extract ray components
        double ox = O.getX(), oy = O.getY(), oz = O.getZ();
        double dx = Direction.getX(), dy = Direction.getY(), dz = Direction.getZ();


        double sum_d_sq = dx*dx + dy*dy + dz*dz;
        double e = ox*ox +oy*oy + oz*oz - R*R - r*r;
        double f = ox*dx + oy*dy + oz*dz;
        double R2P4 = 4.0 * R * R;
  
        double A = sum_d_sq * sum_d_sq;
        double B = 4.0 * sum_d_sq * f;
        double C = 2.0 * sum_d_sq * e + 4.0 * f * f + R2P4 * dy * dy;
        double D = 4.0 * f * e + 2.0 * R2P4 * oy * dy;
        double E = e * e - R2P4 * (r * r - oy * oy);
    
        // Solve quartic equation
        std::vector<double> roots = solveQuartic(A, B, C, D, E);
    
        // Return the smallest positive root (if any)
        double t = INFINITY;
        for (double root : roots) {
            if (root > 1e-6 && root < t)
                t = root;
        }

        if (t != INFINITY)
            return t;
        return INFINITY;
}

// Attributes
void RayTracer::Torus::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setCenter(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("center_radius", [&](Parsing::Object value) {this->setCenterRadius(static_cast<double>(value));});
    this->_setter.registerAttribute("extern_radius", [&](Parsing::Object value) {this->setExternRadius(static_cast<double>(value));});
}

bool RayTracer::Torus::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}


bool RayTracer::isZero(double x)
{
    return std::fabs(x) < EPSILON;
}

// Solves quadratic ax² + bx + c = 0
std::vector<double> RayTracer::solveQuadratic(double a, double b, double c)
{
    std::vector<double> roots;
    if (isZero(a)) {
        if (!isZero(b)) {
            roots.push_back(-c / b);
        }
        return roots;
    }

    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0)
        return roots;
    
    double sqrtD = std::sqrt(discriminant);
    double t1 = (-b - sqrtD) / (2 * a);
    double t2 = (-b + sqrtD) / (2 * a);

    roots.push_back(t1);
    if (!isZero(t1 - t2))
        roots.push_back(t2);
    return roots;
}

// Solves cubic using Cardano’s method
double RayTracer::cbrt_safe(double x)
{
    return (x >= 0) ? std::cbrt(x) : -std::cbrt(-x);
}

std::vector<double> RayTracer::solveCubic(double a, double b, double c, double d)
{
    std::vector<double> roots;

    // If a == 0, it's a quadratic
    if (std::fabs(a) < EPSILON) {
        double discriminant = c * c - 4 * b * d;
        if (std::fabs(b) < EPSILON) return {}; // Not even quadratic

        if (discriminant > 0) {
            double sqrtD = std::sqrt(discriminant);
            roots.push_back((-c + sqrtD) / (2 * b));
            roots.push_back((-c - sqrtD) / (2 * b));
        } else if (std::fabs(discriminant) < EPSILON) {
            roots.push_back(-c / (2 * b));
        }
        return roots;
    }

    // Normalize the equation: x^3 + px^2 + qx + r = 0
    double A = b / a;
    double B = c / a;
    double C = d / a;

    double p = (3 * B - A * A) / 3;
    double q = (2 * A * A * A - 9 * A * B + 27 * C) / 27;
    double discriminant = (q * q) / 4 + (p * p * p) / 27;

    if (discriminant > EPSILON) {
        // One real root
        double sqrtD = std::sqrt(discriminant);
        double u = cbrt_safe(-q / 2 + sqrtD);
        double v = cbrt_safe(-q / 2 - sqrtD);
        double x = u + v - A / 3;
        roots.push_back(x);
    } else if (std::fabs(discriminant) < EPSILON) {
        // Triple or double real root
        double u = cbrt_safe(-q / 2);
        roots.push_back(2 * u - A / 3);
        roots.push_back(-u - A / 3);
    } else {
        // Three real roots
        double phi = std::acos(-q / (2 * std::sqrt(-p * p * p / 27)));
        double t = 2 * std::sqrt(-p / 3);

        roots.push_back(t * std::cos(phi / 3) - A / 3);
        roots.push_back(t * std::cos((phi + 2 * M_PI) / 3) - A / 3);
        roots.push_back(t * std::cos((phi + 4 * M_PI) / 3) - A / 3);
    }

    // Optional: sort roots
    std::sort(roots.begin(), roots.end());
    return roots;
}

// Solve quartic Ax⁴ + Bx³ + Cx² + Dx + E = 0
std::vector<double> RayTracer::solveQuartic(double A, double B, double C, double D, double E)
{
    std::vector<double> roots;

    if (isZero(A)) {
        // Reduce to cubic
        return solveCubic(B, C, D, E);
    }

    // Normalize to x⁴ + a x³ + b x² + c x + d = 0
    double a = B / A;
    double b = C / A;
    double c = D / A;
    double d = E / A;

    // Depressed quartic using Ferrari’s method
    double a2 = a * a;
    double p = -3.0/8.0 * a2 + b;
    double q = 1.0/8.0 * a2 * a - 0.5 * a * b + c;
    double r = -3.0/256.0 * a2 * a2 + 1.0/16.0 * a2 * b - 0.25 * a * c + d;

    if (isZero(r)) {
        // Special case: x(x³ + px + q) = 0
        auto cubicRoots = solveCubic(1, 0, p, q);
        roots.push_back(0);
        roots.insert(roots.end(), cubicRoots.begin(), cubicRoots.end());
    } else {
        // Solve resolvent cubic
        auto cubicRoots = solveCubic(1, -0.5 * p, -r, 0.5 * r * p - 0.125 * q * q);
        if (cubicRoots.empty()) return roots;

        double z = cubicRoots[0];
        double u = std::sqrt(z);
        double v = (isZero(u) ? 0 : q / (2.0 * u));

        auto quad1 = solveQuadratic(1, u, z - v);
        auto quad2 = solveQuadratic(1, -u, z + v);
        roots.insert(roots.end(), quad1.begin(), quad1.end());
        roots.insert(roots.end(), quad2.begin(), quad2.end());
    }

    // Revert translation x → x - a/4
    for (auto &x : roots) {
        x -= a / 4.0;
    }

    // Filter real roots
    std::vector<double> realRoots;
    for (double r : roots) {
        if (!std::isnan(r) && std::isfinite(r))
            realRoots.push_back(r);
    }

    return realRoots;
}
