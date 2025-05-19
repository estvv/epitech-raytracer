/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** RotationMatrix.cpp
*/

#include "RotationMatrix.hpp"

// Constructors
RayTracer::Math::RotationMatrix::RotationMatrix()
{
    this->_rotation = {0, 0, 0};
}

RayTracer::Math::RotationMatrix::RotationMatrix(const RayTracer::Math::Vector3D &rotation)
{
    this->_rotation = rotation;
}

// Destructors
RayTracer::Math::RotationMatrix::~RotationMatrix()
{
}

// Methods
RayTracer::Math::Vector3D RayTracer::Math::RotationMatrix::applyInvertedMatrix(const RayTracer::Math::Vector3D &vector) const
{
    double angleX = this->_rotation.getX() * M_PI / 180.0;
    double angleY = this->_rotation.getY() * M_PI / 180.0;
    double angleZ = this->_rotation.getZ() * M_PI / 180.0;

    RayTracer::Math::AMatrix4D rotateX = {
        {1.0, 0.0,       0.0,        0.0},
        {0.0, cos(angleX), sin(angleX), 0.0},
        {0.0, -sin(angleX), cos(angleX),  0.0},
        {0.0, 0.0,       0.0,        1.0}
    };
    RayTracer::Math::AMatrix4D rotateY = {
        { cos(angleY),  0.0, -sin(angleY), 0.0},
        { 0.0,          1.0, 0.0,         0.0},
        {sin(angleY),  0.0, cos(angleY), 0.0},
        { 0.0,          0.0, 0.0,         1.0}
    };
    RayTracer::Math::AMatrix4D rotateZ = {
        { cos(angleZ), sin(angleZ), 0.0, 0.0},
        { -sin(angleZ),  cos(angleZ), 0.0, 0.0},
        { 0.0,          0.0,         1.0, 0.0},
        { 0.0,          0.0,         0.0, 1.0}
    };
    RayTracer::Math::AMatrix4D rotationMatrix = rotateZ * rotateY * rotateX;

    Math::Vector3D result = Math::Vector3D(vector);
    std::array<Math::Vector4D, 4> matrix = rotationMatrix.getMatrix();
    result.setX(matrix[0][0] * vector.getX() + matrix[0][1] * vector.getY() + matrix[0][2] * vector.getZ());
    result.setY(matrix[1][0] * vector.getX() + matrix[1][1] * vector.getY() + matrix[1][2] * vector.getZ());
    result.setZ(matrix[2][0] * vector.getX() + matrix[2][1] * vector.getY() + matrix[2][2] * vector.getZ());

    return result;
}

RayTracer::Math::Vector3D RayTracer::Math::RotationMatrix::applyMatrix(const RayTracer::Math::Vector3D &vector) const
{
    double angleX = this->_rotation.getX() * M_PI / 180.0;
    double angleY = this->_rotation.getY() * M_PI / 180.0;
    double angleZ = this->_rotation.getZ() * M_PI / 180.0;

    RayTracer::Math::AMatrix4D rotateX = {
        {1.0, 0.0, 0.0, 0.0},
        {0.0, cos(angleX), -sin(angleX), 0.0},
        {0.0, sin(angleX), cos(angleX), 0.0},
        {0.0, 0.0, 0.0, 1.0}
    };
    RayTracer::Math::AMatrix4D rotateY = {
        {cos(angleY), 0.0, sin(angleY), 0.0},
        {0.0, 1.0, 0.0, 0.0},
        {-sin(angleY), 0.0, cos(angleY), 0.0},
        {0.0, 0.0, 0.0, 1.0}
    };
    RayTracer::Math::AMatrix4D rotateZ = {
        {cos(angleZ), -sin(angleZ), 0.0, 0.0},
        {sin(angleZ), cos(angleZ), 0.0, 0.0},
        {0.0, 0.0, 1.0, 0.0},
        {0.0, 0.0, 0.0, 1.0}
    };
    RayTracer::Math::AMatrix4D rotationMatrix = (rotateZ * rotateY) * rotateX;

    Math::Vector3D result = Math::Vector3D(vector);
    std::array<Math::Vector4D, 4> matrix = rotationMatrix.getMatrix();

    result.setX(matrix[0][0] * vector.getX() + matrix[0][1] * vector.getY() + matrix[0][2] * vector.getZ());
    result.setY(matrix[1][0] * vector.getX() + matrix[1][1] * vector.getY() + matrix[1][2] * vector.getZ());
    result.setZ(matrix[2][0] * vector.getX() + matrix[2][1] * vector.getY() + matrix[2][2] * vector.getZ());

    return result;
}

RayTracer::Math::Point3D RayTracer::Math::RotationMatrix::applyInvertedMatrix(const RayTracer::Math::Point3D &point) const
{
    double angleX = this->_rotation.getX() * M_PI / 180.0;
    double angleY = this->_rotation.getY() * M_PI / 180.0;
    double angleZ = this->_rotation.getZ() * M_PI / 180.0;
    RayTracer::Math::AMatrix4D rotateX = {
        {1.0, 0.0, 0.0, 0.0},
        {0.0, cos(angleX), sin(angleX), 0.0},
        {0.0, -sin(angleX), cos(angleX),  0.0},
        {0.0, 0.0,       0.0,        1.0}
    };
    RayTracer::Math::AMatrix4D rotateY = {
        { cos(angleY),  0.0, -sin(angleY), 0.0},
        { 0.0,          1.0, 0.0,         0.0},
        {sin(angleY),  0.0, cos(angleY), 0.0},
        { 0.0,          0.0, 0.0,         1.0}
    };
    RayTracer::Math::AMatrix4D rotateZ = {
        { cos(angleZ), sin(angleZ), 0.0, 0.0},
        { -sin(angleZ),  cos(angleZ), 0.0, 0.0},
        { 0.0,          0.0,         1.0, 0.0},
        { 0.0,          0.0,         0.0, 1.0}
    };
    AMatrix4D rotationMatrix = rotateZ * rotateY * rotateX;

    Math::Point3D result = Math::Point3D(point);
    std::array<Math::Vector4D, 4> matrix = rotationMatrix.getMatrix();

    result.setX(matrix[0][0] * point.getX() + matrix[0][1] * point.getY() + matrix[0][2] * point.getZ());
    result.setY(matrix[1][0] * point.getX() + matrix[1][1] * point.getY() + matrix[1][2] * point.getZ());
    result.setZ(matrix[2][0] * point.getX() + matrix[2][1] * point.getY() + matrix[2][2] * point.getZ());

    return result;
}

RayTracer::Math::Point3D RayTracer::Math::RotationMatrix::applyMatrix(const RayTracer::Math::Point3D &point) const
{
    double angleX = this->_rotation.getX() * M_PI / 180.0;
    double angleY = this->_rotation.getY() * M_PI / 180.0;
    double angleZ = this->_rotation.getZ() * M_PI / 180.0;

    RayTracer::Math::AMatrix4D rotateX = {
        {1.0, 0.0, 0.0, 0.0},
        {0.0, cos(angleX), -sin(angleX), 0.0},
        {0.0, sin(angleX), cos(angleX), 0.0},
        {0.0, 0.0, 0.0, 1.0}
    };
    RayTracer::Math::AMatrix4D rotateY = {
        {cos(angleY), 0.0, sin(angleY), 0.0},
        {0.0, 1.0, 0.0, 0.0},
        {-sin(angleY), 0.0, cos(angleY), 0.0},
        {0.0, 0.0, 0.0, 1.0}
    };
    RayTracer::Math::AMatrix4D rotateZ = {
        {cos(angleZ), -sin(angleZ), 0.0, 0.0},
        {sin(angleZ), cos(angleZ), 0.0, 0.0},
        {0.0, 0.0, 1.0, 0.0},
        {0.0, 0.0, 0.0, 1.0}
    };
    RayTracer::Math::AMatrix4D rotationMatrix = rotateZ * rotateY * rotateX;

    Math::Point3D result = Math::Point3D(point);
    std::array<Math::Vector4D, 4> matrix = rotationMatrix.getMatrix();
    result.setX(matrix[0][0] * point.getX() + matrix[0][1] * point.getY() + matrix[0][2] * point.getZ());
    result.setY(matrix[1][0] * point.getX() + matrix[1][1] * point.getY() + matrix[1][2] * point.getZ());
    result.setZ(matrix[2][0] * point.getX() + matrix[2][1] * point.getY() + matrix[2][2] * point.getZ());

    return result;
}
