/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** AMatrix4D.cpp
*/

#include "AMatrix4D.hpp"

std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Math::AMatrix4D &matrix4D)
{
    std::array<RayTracer::Math::Vector4D, 4> matrix = matrix4D.getMatrix();
    for (int i = 0; i < 4; i++) {
        os << "| ";
        for (int j = 0; j < 4; j++) {
            os << matrix[i][j] << " ";
        }
        os << "|\n";
    }
    return os;
}

RayTracer::Math::AMatrix4D::AMatrix4D()
{
    for (int i = 0; i != 4; i++) {
        this->_matrix[i] = Vector4D();
        this->_matrix[i][i] = 1.0;
    }
}

RayTracer::Math::AMatrix4D::AMatrix4D(Vector4D v0, Vector4D v1, Vector4D v2, Vector4D v3)
{
    this->_matrix[0] = v0;
    this->_matrix[1] = v1;
    this->_matrix[2] = v2;
    this->_matrix[3] = v3;
}


RayTracer::Math::AMatrix4D::~AMatrix4D() {}

RayTracer::Math::Vector3D &RayTracer::Math::AMatrix4D::applyInvertedMatrix(const RayTracer::Math::Vector3D &vector) const
{
    Math::Vector3D *result = new Vector3D(vector);
    return *result;
}

RayTracer::Math::Point3D &RayTracer::Math::AMatrix4D::applyInvertedMatrix(const RayTracer::Math::Point3D &point) const
{
    Math::Point3D *result = new Point3D(point);
    return *result;

}

RayTracer::Math::AMatrix4D RayTracer::Math::AMatrix4D::operator*(const RayTracer::Math::AMatrix4D &other) const
{
    AMatrix4D result;
    auto this_matrix = this->getMatrix();
    auto other_matrix = other.getMatrix();

    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            double sum = 0.0;
            for (int k = 0; k < 4; ++k) {
                sum += this_matrix[k][row] * other_matrix[col][k];
            }
            result._matrix[col][row] = sum;
        }
    }
    return result;
}

const std::array<RayTracer::Math::Vector4D, 4> &RayTracer::Math::AMatrix4D::getMatrix(void) const
{
    return this->_matrix;
}

RayTracer::Math::Vector3D &RayTracer::Math::AMatrix4D::applyMatrix(const RayTracer::Math::Vector3D &vector) const
{
    Math::Vector3D *result = new Vector3D(vector);
    return *result;
}

RayTracer::Math::Point3D &RayTracer::Math::AMatrix4D::applyMatrix(const RayTracer::Math::Point3D &point) const
{
    Math::Point3D *result = new Point3D(point);
    return *result;
}
