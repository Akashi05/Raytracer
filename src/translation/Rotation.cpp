/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** Rotation.cpp
*/

#include "../../include/Rotation.hpp"

RayTracer::Ray Rotation::transform(const RayTracer::Ray& ray) const
{
    Math::Point3D origin = ray.origin;
    Math::Vector3D new_origin = rotation_matrix * Math::Vector3D(origin.x, origin.y, origin.z);
    Math::Vector3D new_direction = rotation_matrix * ray.direction;

    return RayTracer::Ray(Math::Point3D(origin.x, new_origin.y, new_origin.z), new_direction);
}