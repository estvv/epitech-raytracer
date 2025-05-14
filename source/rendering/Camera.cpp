/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

// Headers
#include "Camera.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const Camera &camera)
{
    return os << "(Camera: (FOV: " << camera.getFov() << "), (Origin: " << camera.getOrigin() << "), (Resolution: " << camera.getResolution() << "), (Rotation: " << camera.getRotation() << "), (Screen: " << camera.getScreen() << "))";
}

// Constructors
RayTracer::Camera::Camera() : _resolution(1920, 1080)
{
    this->_origin = Math::Point3D(0, 0, 0);

    Math::Vector3D bottom(2, 0, 0); // 2 units down along Z (top-bottom)
    Math::Vector3D left(0, 0, 2);   // 2 units right along X (left-right)
    Math::Point3D origin = this->_origin - bottom / 2 - left / 2 + Math::Vector3D(0, -1, 0); // move 1 unit back in Y

    this->_screen = Math::Rectangle3D(origin, bottom, left);
}

RayTracer::Camera::Camera(double fov, Math::Point3D origin, Math::Vector3D rotation, Math::Point2D resolution)
{
    double aspectRatio = resolution.getX() / resolution.getY();
    double theta = fov * M_PI / 180;
    double height = 2 * std::tan(theta / 2);
    double width = aspectRatio * height;

    Math::Vector3D bottom(width, 0, 0); // X is horizontal on screen (left/right)
    Math::Vector3D left(0, 0, -height);   // Z is vertical on screen (up/down)

    Math::Point3D screenOrigin = origin - bottom / 2 - left / 2 + Math::Vector3D(0, 1, 0); // push forward in -Y

    this->_origin = origin;
    this->_rotation = rotation;
    this->_resolution = resolution;
    this->_fov = fov;
    this->_screen = Math::Rectangle3D(screenOrigin, bottom, left);
}

RayTracer::Camera::Camera(const Camera &camera)
{
    this->_fov = camera.getFov();
    this->_origin = camera.getOrigin();
    this->_resolution = camera.getResolution();
    this->_rotation = camera.getRotation();
    this->_screen = camera.getScreen();
}

RayTracer::Camera::Camera(Camera &&camera)
{
    this->_fov = camera.getFov();
    this->_origin = camera.getOrigin();
    this->_resolution = camera.getResolution();
    this->_rotation = camera.getRotation();
    this->_screen = camera.getScreen();
}

// Destructors
RayTracer::Camera::~Camera()
{
}

// Operators
RayTracer::Camera &RayTracer::Camera::operator=(const Camera &camera)
{
    this->setFov(camera.getFov());
    this->setOrigin(camera.getOrigin());
    this->setResolution(camera.getResolution());
    this->setRotation(camera.getRotation());
    this->setScreen(camera.getScreen());
    return *this;
}

RayTracer::Camera &RayTracer::Camera::operator=(Camera &&camera)
{
    this->setFov(camera.getFov());
    this->setOrigin(camera.getOrigin());
    this->setResolution(camera.getResolution());
    this->setRotation(camera.getRotation());
    this->setScreen(camera.getScreen());
    return *this;
}

bool RayTracer::Camera::operator==(const Camera &camera)
{
    return this->getFov() == camera.getFov() &&
            this->getOrigin() == camera.getOrigin() &&
            this->getResolution() == camera.getResolution() &&
            this->getRotation() == camera.getRotation() &&
            this->getScreen() == camera.getScreen();
}

bool RayTracer::Camera::operator!=(const Camera &camera)
{
    return !(*this == camera);
}

// Getters
double RayTracer::Camera::getFov(void) const
{
    return this->_fov;
}

RayTracer::Math::Point3D RayTracer::Camera::getOrigin(void) const
{
    return this->_origin;
}

RayTracer::Math::Vector3D RayTracer::Camera::getRotation(void) const
{
    return this->_rotation;
}

RayTracer::Math::Rectangle3D RayTracer::Camera::getScreen(void) const
{
    return this->_screen;
}

RayTracer::Math::Point2D RayTracer::Camera::getResolution(void) const
{
    return this->_resolution;
}

// Setters
void RayTracer::Camera::setFov(double fov)
{
    this->_fov = fov;
}

void RayTracer::Camera::setOrigin(const Math::Point3D &origin)
{
    this->_origin = origin;
}

void RayTracer::Camera::setRotation(const Math::Vector3D &rotation)
{
    this->_rotation = rotation;
}

void RayTracer::Camera::setResolution(const Math::Point2D &resolution)
{
    this->_resolution = resolution;
}

void RayTracer::Camera::setScreen(const Math::Rectangle3D &screen)
{
    this->_screen = screen;
}

// Method
RayTracer::Ray RayTracer::Camera::ray(double u, double v)
{
    //rotate on the X axis to look up and down
    //rotate on the Z axis to look left and right
    Math::Point3D p = this->_screen.pointAt(u + this->_rotation.getZ(), v + this->_rotation.getX());
    Math::Vector3D d = p - this->_origin;

    double angleY = -this->_rotation.getY(); //negative Y for the rotation ot be clockwise
    double cosY = std::cos(angleY);
    double sinY = std::sin(angleY);

    //apply the Y axis rotation to direction vector (barrel roll)
    double newX = d.getX() * cosY + d.getZ() * sinY;
    double newZ = -d.getX() * sinY + d.getZ() * cosY;

    Math::Vector3D rotatedD(newX, d.getY(), newZ);

    return Ray(this->_origin, rotatedD);
}
