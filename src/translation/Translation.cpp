/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** Translation.cpp
*/

#include "../../include/Translation.hpp"

RayTracer::Ray Translation::transform(const RayTracer::Ray& ray) const
{
    Math::Point3D new_origin = ray.origin + (translation_vector * - 1.0);

    return RayTracer::Ray(new_origin, ray.direction);
}
