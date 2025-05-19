/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** limitedCylinder
*/

// Headers
#include "limitedCylinder.hpp"

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IPrimitives> createPrimitive(void)
    {
        return std::make_shared<RayTracer::limitedCylinder>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::limitedCylinder &cylinder)
{
    return os << "(limited Cylinder: (Color: " << cylinder.getColor() << "), (Radius: " << cylinder.getRadius() << "), (Height: " << cylinder.getHeight() << "), (Center: " << cylinder.getCenter() << "), (Material: " << cylinder.getMaterial() << "), (Texture: " << cylinder.getTexture() << "))";
}

// Constructors
RayTracer::limitedCylinder::limitedCylinder()
{
    this->_color = RayTracer::Color();
    this->_radius = 0;
    this->_height = 0;
    this->_center = RayTracer::Math::Point3D();
    this->_rotation = 0.0;
    this->_axis = Math::Axis::NONE;
    this->_material = "";
    this->_texture = "";
    this->_rotationMatrix = RayTracer::Math::RotationMatrix();
    this->_scale = 0;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::limitedCylinder::limitedCylinder(Color color, double radius, double height, RayTracer::Math::Point3D center, std::string material, std::string texture, double scale)
{
    this->_color = color;
    this->_radius = radius;
    this->_height = height;
    this->_center = center;
    this->_material = material;
    this->_texture = texture;
    this->_rotationMatrix = RayTracer::Math::RotationMatrix();
    this->_scale = scale;
    this->initAttributes();
    Logger::info("Constructors:\t" + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::limitedCylinder::limitedCylinder(const limitedCylinder &cylinder)
{
    this->setCenter(cylinder.getCenter());
    this->setColor(cylinder.getColor());
    this->setHeight(cylinder.getHeight());
    this->setRadius(cylinder.getRadius());
    // this->setRotation(cylinder.getRotation());
    this->setAxis(cylinder.getAxis());
    this->setMaterial(cylinder.getMaterial());
    this->setTexture(cylinder.getTexture());
}

RayTracer::limitedCylinder::limitedCylinder(limitedCylinder &&cylinder)
{
    this->setCenter(cylinder.getCenter());
    this->setColor(cylinder.getColor());
    this->setHeight(cylinder.getHeight());
    this->setRadius(cylinder.getRadius());
    // this->setRotation(cylinder.getRotation());
    this->setAxis(cylinder.getAxis());
    this->setMaterial(cylinder.getMaterial());
    this->setTexture(cylinder.getTexture());
}

// Destructors
RayTracer::limitedCylinder::~limitedCylinder()
{
}

// Operators
RayTracer::limitedCylinder &RayTracer::limitedCylinder::operator=(const limitedCylinder &cylinder)
{
    this->setCenter(cylinder.getCenter());
    this->setColor(cylinder.getColor());
    this->setHeight(cylinder.getHeight());
    this->setRadius(cylinder.getRadius());
    // this->setRotation(cylinder.getRotation());
    this->setAxis(cylinder.getAxis());
    this->setMaterial(cylinder.getMaterial());
    this->setTexture(cylinder.getTexture());
    return *this;
}

RayTracer::limitedCylinder &RayTracer::limitedCylinder::operator=(limitedCylinder &&cylinder)
{
    this->setCenter(cylinder.getCenter());
    this->setColor(cylinder.getColor());
    this->setHeight(cylinder.getHeight());
    this->setRadius(cylinder.getRadius());
    // this->setRotation(cylinder.getRotation());
    this->setAxis(cylinder.getAxis());
    this->setMaterial(cylinder.getMaterial());
    this->setTexture(cylinder.getTexture());
    return *this;
}

bool RayTracer::limitedCylinder::operator==(const limitedCylinder &obj) const
{
    return this->getRotation() == obj.getRotation() && this->getAxis() == obj.getAxis() && this->getColor() == obj.getColor() && this->getMaterial() == obj.getMaterial() && this->getCenter() == obj.getCenter() && this->getTexture() == obj.getTexture();
}

bool RayTracer::limitedCylinder::operator!=(const limitedCylinder &obj) const
{
    return this->getRotation() != obj.getRotation() || this->getAxis() != obj.getAxis() || this->getColor() != obj.getColor() || this->getMaterial() != obj.getMaterial() || this->getCenter() != obj.getCenter() || this->getTexture() != obj.getTexture();
}

// Getters
RayTracer::Math::Point3D RayTracer::limitedCylinder::getCenter(void) const
{
    return this->_center;
}

double RayTracer::limitedCylinder::getRadius(void) const
{
    return this->_radius;
}

double RayTracer::limitedCylinder::getHeight(void) const
{
    return this->_height;
}

RayTracer::Color RayTracer::limitedCylinder::getColor(void) const
{
    return this->_color;
}

std::string RayTracer::limitedCylinder::getType(void) const
{
    return "limitedCylinder";
}

double RayTracer::limitedCylinder::getRotation(void) const
{
    return this->_rotation;
}

RayTracer::Math::Axis RayTracer::limitedCylinder::getAxis(void) const
{
    return this->_axis;
}

std::string RayTracer::limitedCylinder::getMaterial(void) const
{
    return this->_material;
}

std::string RayTracer::limitedCylinder::getTexture(void) const
{
    return this->_texture;
}

// Setters
void RayTracer::limitedCylinder::setColor(const Color &color)
{
    this->_color = color;
}

void RayTracer::limitedCylinder::setRadius(double radius)
{
    this->_radius = radius;
}

void RayTracer::limitedCylinder::setHeight(double height)
{
    this->_height = height;
}

void RayTracer::limitedCylinder::setCenter(const Math::Point3D &center)
{
    this->_center = center;
}

void RayTracer::limitedCylinder::setRotation(const Math::Vector3D &rotation)
{
    this->_rotationMatrix = rotation;
    // this->_rotation = rotation;
}

void RayTracer::limitedCylinder::setAxis(const Math::Axis &axis)
{
    this->_axis = axis;
}

void RayTracer::limitedCylinder::setMaterial(const std::string &material)
{
    this->_material = material;
}

void RayTracer::limitedCylinder::setTexture(const std::string &texture)
{
    this->_texture = texture;
}

void RayTracer::limitedCylinder::setScale(double scale)
{
    this->_scale = scale;
}

// Methods
void RayTracer::limitedCylinder::scaling(void)
{
    this->_radius *= this->_scale;
    this->_height *= this->_scale;
}

RayTracer::Math::Vector3D RayTracer::limitedCylinder::normalAt(const RayTracer::Math::Point3D &point) const
{
    using RayTracer::Math::Vector3D;
    using RayTracer::Math::Point3D;

    // Transform point to local space
    Math::Point3D localPoint = this->_rotationMatrix.applyInvertedMatrix(point);
    Math::Point3D localCenter = this->_rotationMatrix.applyInvertedMatrix(this->getCenter());

    double halfHeight = this->_height / 2.0;
    double zTop = localCenter.getZ() + halfHeight;
    double zBottom = localCenter.getZ() - halfHeight;
    double z = localPoint.getZ();
    const double epsilon = 1e-6;

    Math::Vector3D localNormal;
    if (std::abs(z - zTop) < epsilon) {
        localNormal = Math::Vector3D(0, 0, 1);
    } else if (std::abs(z - zBottom) < epsilon) {
        localNormal = Math::Vector3D(0, 0, -1);
    } else {
        localNormal = Math::Vector3D(
            localPoint.getX() - localCenter.getX(),
            localPoint.getY() - localCenter.getY(),
            0
        ).normalized();
    }

    // Transform normal back to world space
    return this->_rotationMatrix.applyMatrix(localNormal).normalized();
}
double RayTracer::limitedCylinder::getHitDistance(const RayTracer::Ray &ray) const
{
    RayTracer::Ray localRay = {this->_rotationMatrix.applyInvertedMatrix(ray.getOrigin()), this->_rotationMatrix.applyInvertedMatrix(ray.getDirection())};
    RayTracer::Math::Point3D localCenter = this->_rotationMatrix.applyInvertedMatrix(this->getCenter());
    RayTracer::Math::Vector3D oc = localRay.getOrigin() - localCenter;
    RayTracer::Math::Vector3D d = localRay.getDirection();

    double a = d.getX() * d.getX() + d.getY() * d.getY();
    double b = 2 * (oc.getX() * d.getX() + oc.getY() * d.getY());
    double c = oc.getX() * oc.getX() + oc.getY() * oc.getY() - this->_radius * this->_radius;

    double discriminant = b * b - 4 * a * c;
    double z0 = localCenter.getZ() - (this->_height / 2.0);
    double z1 = localCenter.getZ() + (this->_height / 2.0);

    double t_hit = std::numeric_limits<double>::infinity();

    // --- Check side hits
    if (discriminant >= 0 && a > 1e-6) {
        double sqrt_disc = std::sqrt(discriminant);
        double t0 = (-b - sqrt_disc) / (2 * a);
        double t1 = (-b + sqrt_disc) / (2 * a);

        for (double t : {t0, t1}) {
            if (t < 0) continue;
            double z = localRay.getOrigin().getZ() + t * d.getZ();
            if (z >= z0 && z <= z1) {
                if (t < t_hit)
                    t_hit = t;
            }
        }
    }

    // --- Check caps
    if (std::abs(d.getZ()) > 1e-6) { // avoid division by 0

        // Bottom cap
        double t_cap = (z0 - localRay.getOrigin().getZ()) / d.getZ();
        if (t_cap >= 0) {
            double x = localRay.getOrigin().getX() + t_cap * d.getX();
            double y = localRay.getOrigin().getY() + t_cap * d.getY();
            double dx = x - localCenter.getX();
            double dy = y - localCenter.getY();
            if ((dx * dx + dy * dy) <= this->_radius * this->_radius) {
                if (t_cap < t_hit)
                    t_hit = t_cap;
            }
        }

        // Top cap
        t_cap = (z1 - localRay.getOrigin().getZ()) / d.getZ();
        if (t_cap >= 0) {
            double x = localRay.getOrigin().getX() + t_cap * d.getX();
            double y = localRay.getOrigin().getY() + t_cap * d.getY();
            double dx = x - localCenter.getX();
            double dy = y - localCenter.getY();
            if ((dx * dx + dy * dy) <= this->_radius * this->_radius) {
                if (t_cap < t_hit)
                    t_hit = t_cap;
            }
        }
    }

    return t_hit;
}


RayTracer::Math::RotationMatrix RayTracer::limitedCylinder::getMatrix(void)
{
    return this->_rotationMatrix;
}

void RayTracer::limitedCylinder::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

std::pair<double, double> RayTracer::limitedCylinder::getUV(Math::Point3D &point) const
{
    Math::Vector3D dp = this->_rotationMatrix.applyInvertedMatrix(point) - this->_rotationMatrix.applyInvertedMatrix(this->_center);

    double halfHeight = this->_height / 2.0;

    if (std::abs(dp.getZ()) >= halfHeight - 1e-6) {
        double u = 0.5 + (dp.getX() / (2.0 * this->_radius));
        double v = 0.5 + (dp.getY() / (2.0 * this->_radius));
        return {u, v};
    }

    double u = 0.5 + std::atan2(dp.getY(), dp.getX()) / (2.0 * M_PI);
    double v = 0.5 + (dp.getZ() / this->_height);
    return {u, v};
}

// Attributes
void RayTracer::limitedCylinder::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setCenter(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("radius", [&](Parsing::Object value) {this->setRadius(static_cast<double>(value));});
    this->_setter.registerAttribute("height", [&](Parsing::Object value) {this->setHeight(static_cast<double>(value));});
    this->_setter.registerAttribute("rotation", [&](Parsing::Object value) {this->setRotation(static_cast<Math::Vector3D>(value));});
    this->_setter.registerAttribute("axis", [&](Parsing::Object value) {this->setAxis(static_cast<Math::Axis>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
    this->_setter.registerAttribute("texture", [&](Parsing::Object value) {this->setTexture(static_cast<std::string>(value));});
    this->_setter.registerAttribute("scale", [&](Parsing::Object value) {this->setScale(static_cast<double>(value));});
}

bool RayTracer::limitedCylinder::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
