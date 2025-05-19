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
    this->_scale = 0;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Torus::Torus(Color color, double centerRadius, double externRadius, Math::Point3D center, std::string material, std::string texture, double scale)
{
    this->_color = color;
    this->_center = center;
    this->_centerRadius = centerRadius;
    this->_externRadius = externRadius;
    this->_material = material;
    this->_texture = texture;
    this->_scale = scale;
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

void RayTracer::Torus::setRotation(const Math::Vector3D rotation)
{
    this->_rotationMatrix = Math::RotationMatrix(rotation);
}

void RayTracer::Torus::setScale(double scale)
{
    this->_scale = scale;
}

// Methods
void RayTracer::Torus::scaling(void)
{
}

double RayTracer::Torus::getHitDistance(const RayTracer::Ray &ray) const
{
    if (this->getAxis() != Math::Axis::Y)
        return INFINITY;

    // Transform ray to torus local space (Y-axis aligned)
    RayTracer::Ray localRay = {this->_rotationMatrix.applyInvertedMatrix(ray.getOrigin()), this->_rotationMatrix.applyInvertedMatrix(ray.getDirection())};

    Math::Vector3D O = localRay.getOrigin() - this->_rotationMatrix.applyInvertedMatrix(this->_center);
    Math::Vector3D D = localRay.getDirection();

    // Torus parameters
    double R = this->_centerRadius;  // major radius (distance from center to tube center)
    double r = this->_externRadius;  // minor radius (tube radius)

    // Precompute values
    double ox = O.getX(), oy = O.getY(), oz = O.getZ();
    double dx = D.getX(), dy = D.getY(), dz = D.getZ();

    // For Y-axis aligned torus: (sqrt(x² + z²) - R)² + y² = r²
    double sum_d_sq = dx*dx + dy*dy + dz*dz;
    double sum_o_sq = ox*ox + oy*oy + oz*oz;
    double dot_od = ox*dx + oy*dy + oz*dz;
    double R_sq = R*R;
    double r_sq = r*r;

    // Quartic equation coefficients for Y-axis aligned torus
    double a = sum_d_sq * sum_d_sq;
    double b = 4.0 * sum_d_sq * dot_od;
    double c = 2.0 * sum_d_sq * (sum_o_sq - (R_sq + r_sq)) +
               4.0 * dot_od * dot_od +
               4.0 * R_sq * dy*dy;
    double d = 4.0 * dot_od * (sum_o_sq - (R_sq + r_sq)) +
               8.0 * R_sq * oy*dy;
    double e = (sum_o_sq - (R_sq + r_sq)) * (sum_o_sq - (R_sq + r_sq)) -
               4.0 * R_sq * (r_sq - oy*oy);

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

RayTracer::Math::Vector3D RayTracer::Torus::normalAt(const RayTracer::Math::Point3D &point) const
{
    // Convert point to torus local space (Y-axis aligned)
    Math::Vector3D p = this->_rotationMatrix.applyInvertedMatrix(point) - this->_rotationMatrix.applyInvertedMatrix(this->_center);
    double x = p.getX(), y = p.getY(), z = p.getZ();
    double R = this->_centerRadius;

    // For Y-axis aligned torus: (sqrt(x² + z²) - R)² + y² = r²
    double sum_xz_sq = x*x + z*z;
    double sqrt_xz = sqrt(sum_xz_sq);

    // Handle degenerate case (point on Y-axis)
    if (sqrt_xz < 1e-6) {
        return Math::Vector3D(0, (y > 0) ? 1 : -1, 0);
    }

    // Compute normal components
    double nx = x * (1.0 - R / sqrt_xz);
    double ny = y;
    double nz = z * (1.0 - R / sqrt_xz);
    Math::Vector3D normal = Math::Vector3D(nx, ny, nz);

    return this->_rotationMatrix.applyMatrix(normal).normalized();
}

std::pair<double, double> RayTracer::Torus::getUV(Math::Point3D &point) const
{
    Math::Vector3D p = this->_rotationMatrix.applyInvertedMatrix(point) - this->_rotationMatrix.applyInvertedMatrix(this->_center);
    double x = p.getX(), y = p.getY(), z = p.getZ();
    double R = this->_centerRadius;

    // Calculate U (around the torus)
    double phi = atan2(z, x);
    double u = (phi + M_PI) / (2.0 * M_PI);

    // Calculate V (around the tube)
    double theta = atan2(y, sqrt(x*x + z*z) - R);
    double v = (theta + M_PI) / (2.0 * M_PI);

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
    this->_setter.registerAttribute("rotation", [&](Parsing::Object value) {this->setRotation(static_cast<Math::Vector3D>(value));});
    this->_setter.registerAttribute("scale", [&](Parsing::Object value) {this->setScale(static_cast<double>(value));});
}

void RayTracer::Torus::rotation(void)
{
}

void RayTracer::Torus::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}


bool RayTracer::Torus::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
