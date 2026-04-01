#include "tasks.hpp"

double Math::Vector3D::length()
{
    double distance = std::sqrt(_x * _x + _y * _y + _z * _z);

    return distance;
}

double  Math::Vector3D::dot(const Vector3D& other) const {
    return _x * other._x + _y * other._y + _z * other._z;
}