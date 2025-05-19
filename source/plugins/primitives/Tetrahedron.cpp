/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Tétrahedron.cpp
*/

// Headers
#include "Tetrahedron.hpp"

// Libraries
#include <memory>

// Functions
extern "C"
{
    std::shared_ptr<RayTracer::IPrimitives> createPrimitive(void)
    {
        return std::make_shared<RayTracer::Tetrahedron>();
    }
}

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Tetrahedron &tetrahedron)
{
    return os << "(Tetrahedron: (Color: " << tetrahedron.getColor() << "), (Centroid: " << tetrahedron.getCentroid() << "), (Axis: " << tetrahedron.getAxis() << "), (Texture: " << tetrahedron.getTexture() << "))";
}

// Constructors
RayTracer::Tetrahedron::Tetrahedron()
{
    this->_color = RayTracer::Color();
    this->_a = RayTracer::Math::Point3D();
    this->_b = RayTracer::Math::Point3D();
    this->_c = RayTracer::Math::Point3D();
    this->_d = RayTracer::Math::Point3D();
    this->_axis = RayTracer::Math::NONE;
    this->_material = "";
    this->_texture = "";
    this->_centroid = RayTracer::Math::Point3D();
    this->_rotationMatrix = Math::RotationMatrix();
    this->_scale = 0;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Tetrahedron::Tetrahedron(Color color, Math::Point3D centroid, Math::Axis axis, std::string material, std::string texture, double scale)
{
    this->_color = color;
    this->_axis = axis;
    this->_centroid = centroid;
    this->_a = RayTracer::Math::Point3D(centroid.getX() - 0.5, centroid.getY() - 0.33, centroid.getZ() - 0.335);
    this->_b = RayTracer::Math::Point3D(centroid.getX() + 0.5, centroid.getY() - 0.33, centroid.getZ() - 0.335);
    this->_c = RayTracer::Math::Point3D(centroid.getX(), centroid.getY() - 0.33, centroid.getZ() + 0.835);
    this->_d = RayTracer::Math::Point3D(centroid.getX(), centroid.getY() + 0.834, centroid.getZ() + 0.33);
    this->_material = material;
    this->_texture = texture;
    this->_scale = scale;
    this->initAttributes();
    Logger::info("Construction of: " + Logger::coloring(toString(*this), MY_GREEN));
}

RayTracer::Tetrahedron::Tetrahedron(const Tetrahedron &tetrahedron)
{
    this->setColor(tetrahedron.getColor());
    this->setCentroid(tetrahedron.getCentroid());
    this->setAxis(tetrahedron.getAxis());
    this->setMaterial(tetrahedron.getMaterial());
    this->setTexture(tetrahedron.getTexture());
}

RayTracer::Tetrahedron::Tetrahedron(Tetrahedron &&tetrahedron)
{
    this->setColor(tetrahedron.getColor());
    this->setCentroid(tetrahedron.getCentroid());
    this->setAxis(tetrahedron.getAxis());
    this->setMaterial(tetrahedron.getMaterial());
    this->setTexture(tetrahedron.getTexture());
}

// Destructors
RayTracer::Tetrahedron::~Tetrahedron()
{
}

// Operators
RayTracer::Tetrahedron &RayTracer::Tetrahedron::operator=(const Tetrahedron &tetrahedron)
{
    this->setColor(tetrahedron.getColor());
    this->setCentroid(tetrahedron.getCentroid());
    this->setAxis(tetrahedron.getAxis());
    this->setMaterial(tetrahedron.getMaterial());
    this->setTexture(tetrahedron.getTexture());
    return *this;
}

RayTracer::Tetrahedron &RayTracer::Tetrahedron::operator=(Tetrahedron &&tetrahedron)
{
    this->setColor(tetrahedron.getColor());
    this->setCentroid(tetrahedron.getCentroid());
    this->setAxis(tetrahedron.getAxis());
    this->setMaterial(tetrahedron.getMaterial());
    this->setTexture(tetrahedron.getTexture());
    return *this;
}

bool RayTracer::Tetrahedron::operator==(const Tetrahedron &obj) const
{
    return this->getAxis() == obj.getAxis() && this->getColor() == obj.getColor() && this->getMaterial() == obj.getMaterial()  && this->getTexture() == obj.getTexture();
}

bool RayTracer::Tetrahedron::operator!=(const Tetrahedron &obj) const
{
    return this->getAxis() != obj.getAxis() || this->getColor() != obj.getColor() || this->getMaterial() != obj.getMaterial() || this->getTexture() != obj.getTexture();
}

// Getters
RayTracer::Color RayTracer::Tetrahedron::getColor(void) const
{
    return this->_color;
}

RayTracer::Math::Point3D RayTracer::Tetrahedron::getCentroid(void) const
{
    return this->_centroid;
}

RayTracer::Math::Axis RayTracer::Tetrahedron::getAxis(void) const
{
    return this->_axis;
}


std::string RayTracer::Tetrahedron::getMaterial(void) const
{
    return this->_material;
}

std::string RayTracer::Tetrahedron::getType(void) const
{
    return "Tetrahedron";
}

std::string RayTracer::Tetrahedron::getTexture(void) const
{
    return this->_texture;
}

// Setters
void RayTracer::Tetrahedron::setColor(const RayTracer::Color color)
{
    this->_color = color;
}

void RayTracer::Tetrahedron::setCentroid(const RayTracer::Math::Point3D centroid)
{
    this->_centroid = centroid;
    this->_a = RayTracer::Math::Point3D(centroid.getX() - 0.5, centroid.getY() - 0.33, centroid.getZ() - 0.335);
    this->_b = RayTracer::Math::Point3D(centroid.getX() + 0.5, centroid.getY() - 0.33, centroid.getZ() - 0.335);
    this->_c = RayTracer::Math::Point3D(centroid.getX(), centroid.getY() - 0.33, centroid.getZ() + 0.835);
    this->_d = RayTracer::Math::Point3D(centroid.getX(), centroid.getY() + 0.834, centroid.getZ() + 0.33);
}

void RayTracer::Tetrahedron::setAxis(const RayTracer::Math::Axis &axis)
{
    this->_axis = axis;
}

void RayTracer::Tetrahedron::setRotation(const Math::RotationMatrix &rotation)
{
    this->_rotationMatrix = Math::RotationMatrix(rotation);

    // Transform base and apex points relative to centroid
    auto localize = [&](Math::Point3D &p) {
        Math::Vector3D rel = p - this->_centroid;
        rel = this->_rotationMatrix.applyMatrix(rel);
        p = this->_centroid + rel;
    };

    localize(this->_a);
    localize(this->_b);
    localize(this->_c);
    localize(this->_d);
}

void RayTracer::Tetrahedron::setMaterial(const std::string &material)
{
    this->_material = material;
}

void RayTracer::Tetrahedron::setTexture(const std::string &texture)
{
    this->_texture = texture;
}

void RayTracer::Tetrahedron::setScale(double scale)
{
    this->_scale = scale;
}

// Methods
void RayTracer::Tetrahedron::scaling(void)
{
}

RayTracer::Math::Vector3D RayTracer::Tetrahedron::normalAt(const RayTracer::Math::Point3D &point[[maybe_unused]]) const
{
    const auto &[p1, p2, p3] = this->_lastFace;

    // Compute local-space normal
    RayTracer::Math::Vector3D edge1 = p2 - p1;
    RayTracer::Math::Vector3D edge2 = p3 - p1;
    RayTracer::Math::Vector3D localNormal = edge1.cross(edge2).normalized();

    // Transform normal to world space correctly (with inverse transpose)
    RayTracer::Math::Vector3D worldNormal = this->_rotationMatrix.applyMatrix(localNormal).normalized();

    return worldNormal;
}

double HitFace(const RayTracer::Ray &ray, RayTracer::Math::Point3D p1, RayTracer::Math::Point3D p2, RayTracer::Math::Point3D p3)
{
    RayTracer::Math::Vector3D edge1 = p2 - p1;
    RayTracer::Math::Vector3D edge2 = p3 - p1;

    RayTracer::Math::Vector3D h = ray.getDirection().cross(edge2);
    double det = edge1.dot(h);

    if (std::fabs(det) < 1e-6)
        return INFINITY;

    double invDet = 1.0 / det;
    RayTracer::Math::Vector3D s = ray.getOrigin() - p1;
    double u = s.dot(h) * invDet;
    if (u < 0.0 || u > 1.0)
        return INFINITY;

    RayTracer::Math::Vector3D q = s.cross(edge1);
    double v = ray.getDirection().dot(q) * invDet;
    if (v < 0.0 || (u + v) > 1.0)
        return INFINITY;

    double t = edge2.dot(q) * invDet;
    if (t < 0.0)
        return INFINITY;

    return t;
}

double RayTracer::Tetrahedron::getHitDistance(const RayTracer::Ray &ray) const
{
    double closestT = INFINITY;

    RayTracer::Math::Point3D origin = this->_centroid + this->_rotationMatrix.applyInvertedMatrix(ray.getOrigin() - this->_centroid);
    RayTracer::Math::Vector3D direction = this->_rotationMatrix.applyInvertedMatrix(ray.getDirection());
    RayTracer::Ray localRay(origin, direction);

    double t = HitFace(localRay, this->_a, this->_b, this->_c);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_a, this->_b, this->_c};
            closestT = t;
    }

    t = HitFace(localRay, this->_a, this->_c, this->_d);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_a, this->_c, this->_d};
        closestT = t;
    }

    t = HitFace(localRay, this->_a, this->_d, this->_b);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_a, this->_d, this->_b};
        closestT = t;
    }

    t = HitFace(localRay, this->_b, this->_d, this->_c);
    if (t < closestT && t > EPSILON) {
        this->_lastFace = {this->_b, this->_d, this->_c};
        closestT = t;
    }

    return closestT;
}

RayTracer::Math::RotationMatrix RayTracer::Tetrahedron::getMatrix(void)
{
    return this->_rotationMatrix;
}

void RayTracer::Tetrahedron::display(void)
{
    Logger::debug("Attributes:\t" + Logger::coloring(toString(*this), MY_BLUE));
}

std::pair<double, double> RayTracer::Tetrahedron::getUV(Math::Point3D &point) const
{
    auto &[v0, v1, v2] = this->_lastFace;

    RayTracer::Math::Vector3D v0v1 = v1 - v0;
    RayTracer::Math::Vector3D v0v2 = v2 - v0;
    RayTracer::Math::Vector3D v0p = this->_rotationMatrix.applyInvertedMatrix(point) - v0;

    double d00 = v0v1.dot(v0v1);
    double d01 = v0v1.dot(v0v2);
    double d11 = v0v2.dot(v0v2);
    double d20 = v0p.dot(v0v1);
    double d21 = v0p.dot(v0v2);

    double denom = d00 * d11 - d01 * d01;
    if (denom == 0)
        return {0.0, 0.0};

    double v = (d11 * d20 - d01 * d21) / denom;
    double w = (d00 * d21 - d01 * d20) / denom;
    double u = 1.0 - v - w;

    Math::Vector3D uv0(0.0, 0.0, 0.0);
    Math::Vector3D uv1(1.0, 0.0, 0.0);
    Math::Vector3D uv2(0.5, 1.0, 0.0);

    double u_coord = uv0.getX() * u + uv1.getX() * v + uv2.getX() * w;
    double v_coord = uv0.getY() * u + uv1.getY() * v + uv2.getY() * w;

    return {u_coord, v_coord};
}

// Attributes
void RayTracer::Tetrahedron::initAttributes(void)
{
    this->_setter.registerAttribute("color", [&](Parsing::Object value) {this->setColor(static_cast<Color>(value));});
    this->_setter.registerAttribute("axis", [&](Parsing::Object value) {this->setAxis(static_cast<Math::Axis>(value));});
    this->_setter.registerAttribute("rotation", [&](Parsing::Object value) {this->setRotation(static_cast<Math::RotationMatrix>(value));});
    this->_setter.registerAttribute("position", [&](Parsing::Object value) {this->setCentroid(static_cast<Math::Point3D>(value));});
    this->_setter.registerAttribute("angle", [&](Parsing::Object value) {this->setRotation(static_cast<Math::Vector3D>(value));});
    this->_setter.registerAttribute("material", [&](Parsing::Object value) {this->setMaterial(static_cast<std::string>(value));});
    this->_setter.registerAttribute("texture", [&](Parsing::Object value) {this->setTexture(static_cast<std::string>(value));});
    this->_setter.registerAttribute("scale", [&](Parsing::Object value) {this->setScale(static_cast<double>(value));});
}

bool RayTracer::Tetrahedron::setAttribute(const std::string &key, Parsing::Object value)
{
    return this->_setter.setAttribute(key, value);
}
