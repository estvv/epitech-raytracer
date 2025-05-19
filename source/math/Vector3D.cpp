/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Vector3D
*/

// Headers
#include "Vector3D.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Math::Vector3D &vector)
{
	return os << "(Vector3D: " << vector.getX() << ", " << vector.getY() << ", " << vector.getZ() << ")";
}

// Constructors
RayTracer::Math::Vector3D::Vector3D()
{
    this->_x = 0;
    this->_y = 0;
    this->_z = 0;
}

RayTracer::Math::Vector3D::Vector3D(double x, double y, double z)
{
    this->_x = x;
    this->_y = y;
    this->_z = z;
}

RayTracer::Math::Vector3D::Vector3D(const Vector3D &vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
}

RayTracer::Math::Vector3D::Vector3D(Vector3D &&vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
}

// Destructors
RayTracer::Math::Vector3D::~Vector3D()
{
}

// Operators
RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator=(const Vector3D &vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
    return *this;
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator=(Vector3D &&vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
    return *this;
}

bool RayTracer::Math::Vector3D::operator==(const Vector3D &vector) const
{
    return this->_x == vector._x && this->_y == vector._y && this->_z == vector._z;
}

bool RayTracer::Math::Vector3D::operator!=(const Vector3D &vector) const
{
    return this->_x != vector._x || this->_y != vector._y || this->_z != vector._z;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator+(const Vector3D &vector) const
{
    return RayTracer::Math::Vector3D(this->_x + vector._x, this->_y + vector._y, this->_z + vector._z);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator+=(const Vector3D &vector)
{
    this->_x += vector._x;
    this->_y += vector._y;
    this->_z += vector._z;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator-(const Vector3D &vector) const
{
    return RayTracer::Math::Vector3D(this->_x - vector._x, this->_y - vector._y, this->_z - vector._z);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator-=(const Vector3D &vector)
{
    this->_x -= vector._x;
    this->_y -= vector._y;
    this->_z -= vector._z;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator*(const Vector3D &vector) const
{
    return RayTracer::Math::Vector3D(this->_x * vector._x, this->_y * vector._y, this->_z * vector._z);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator*=(const Vector3D &vector)
{
    this->_x *= vector._x;
    this->_y *= vector._y;
    this->_z *= vector._z;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator/(const Vector3D &vector) const
{
    return RayTracer::Math::Vector3D(this->_x / vector._x, this->_y / vector._y, this->_z / vector._z);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator/=(const Vector3D &vector)
{
    this->_x /= vector._x;
    this->_y /= vector._y;
    this->_z /= vector._z;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator+(double value) const
{
    return RayTracer::Math::Vector3D(this->_x + value, this->_y + value, this->_z + value);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator+=(double value)
{
    this->_x += value;
    this->_y += value;
    this->_z += value;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator-(double value) const
{
    return RayTracer::Math::Vector3D(this->_x - value, this->_y - value, this->_z - value);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator-=(double value)
{
    this->_x -= value;
    this->_y -= value;
    this->_z -= value;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator*(double value) const
{
    return RayTracer::Math::Vector3D(this->_x * value, this->_y * value, this->_z * value);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator*=(double value)
{
    this->_x *= value;
    this->_y *= value;
    this->_z *= value;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator/(double value) const
{
    return RayTracer::Math::Vector3D(this->_x / value, this->_y / value, this->_z / value);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator/=(double value)
{
    this->_x /= value;
    this->_y /= value;
    this->_z /= value;
    return *this;
}

// Getters
double RayTracer::Math::Vector3D::getX(void) const
{
    return this->_x;
}

double RayTracer::Math::Vector3D::getY(void) const
{
    return this->_y;
}

double RayTracer::Math::Vector3D::getZ(void) const
{
    return this->_z;
}

// Setters
void RayTracer::Math::Vector3D::setX(const double &x)
{
    this->_x = x;
}

void RayTracer::Math::Vector3D::setY(const double &y)
{
    this->_y = y;
}

void RayTracer::Math::Vector3D::setZ(const double &z)
{
    this->_z = z;
}


// Methods
double RayTracer::Math::Vector3D::length(void) const
{
    return fabs(sqrt(pow(this->_x, 2) + pow(this->_y, 2) + pow(this->_z, 2)));
}

double RayTracer::Math::Vector3D::dot(const Vector3D &other) const
{
    return this->_x * other._x + this->_y * other._y + this->_z * other._z;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::normalized(void) const
{
    double len = this->length();

    if (len != 0)
        return Vector3D(this->_x / len, this->_y / len, this->_z / len);
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::cross(const Vector3D &other) const
{
    return Vector3D(
        this->_y * other._z - this->_z * other._y,
        this->_z * other._x - this->_x * other._z,
        this->_x * other._y - this->_y * other._x
    );
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::rotation(double angle, RayTracer::Math::Point3D &centroid, RayTracer::Math::Axis axis)
{
    if (axis == RayTracer::Math::Axis::NONE)
        return *this;

    float angleRad = angle * M_PI / 180.0;
    float cosA = std::cos(angleRad);
    float sinA = std::sin(angleRad);
    double x = this->getX() - centroid.getX();
    double y = this->getY() - centroid.getY();
    double z = this->getZ() - centroid.getZ();

    if (axis == RayTracer::Math::Axis::X) {
        double yRot = y * cosA - z * sinA;
        double zRot = y * sinA + z * cosA;

        this->setY(yRot + centroid.getY());
        this->setZ(zRot + centroid.getZ());
    } else if (axis == RayTracer::Math::Axis::Y) {
        double xRot = x * cosA - z * sinA;
        double zRot = x * sinA + z * cosA;

        this->setX(xRot + centroid.getX());
        this->setZ(zRot + centroid.getZ());
    } else if (axis == RayTracer::Math::Axis::Z) {
        double xRot = x * cosA - y * sinA;
        double yRot = x * sinA + y * cosA;

        this->setX(xRot + centroid.getX());
        this->setY(yRot + centroid.getY());
    }
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::reflect(const Vector3D &normal) const
{
    return *this - normal * (2 * this->dot(normal));
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::inverted(void) const
{
    return Vector3D(-this->_x, -this->_y, -this->_z);
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::randomHemisphereDirection(const Vector3D &normal)
{
    Vector3D tangent;
    double u = static_cast<double>(rand()) / RAND_MAX;
    double v = static_cast<double>(rand()) / RAND_MAX;

    double r = std::sqrt(1.0 - u * u);
    double phi = 2.0 * M_PI * v;

    double x = r * std::cos(phi);
    double y = r * std::sin(phi);
    double z = u;

    if (std::fabs(normal.getX()) > std::abs(normal.getZ()))
        tangent = Vector3D(-normal.getY(), normal.getX(), 0).normalized();
    else
        tangent = Vector3D(0, -normal.getZ(), normal.getY()).normalized();

    Vector3D bitangent = normal.cross(tangent).normalized();
    Vector3D worldDir = tangent * x + bitangent * y + normal * z;

    return worldDir.normalized();
}
