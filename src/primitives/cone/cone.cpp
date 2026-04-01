/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** cone.cpp
*/

#include "../../../include/Cone.hpp"
#include <cmath>
#include <iostream>

/**
 * @brief Vérifie si un rayon intersecte le cône.
 * @param ray Rayon testé.
 * @param t Distance à l'intersection (modifiée si collision détectée).
 * @param normal Normale du cône à l'intersection.
 * @return true si le rayon touche le cône, sinon false.
 * 
 * Cette méthode applique d'abord les *transformations* au rayon,
 * puis résout l'équation quadratique du cône *x² + y² - k²z² = 0* 
 * pour déterminer s'il y a une intersection.
 */
bool Cone::hits(const RayTracer::Ray& ray, double& t, Math::Vector3D& normal) const
{
    RayTracer::Ray transformed_ray = ray;
    for (const auto& transform : transformations) {
        transformed_ray = transform->transform(transformed_ray);
    }
    Math::Vector3D d = transformed_ray.direction;
    Math::Vector3D o = transformed_ray.origin - apex;
    double k = std::tan(angle);

    double a = d.x * d.x + d.y * d.y - k * k * d.z * d.z;
    double b = 2 * (d.x * o.x + d.y * o.y - k * k * d.z * o.z);
    double c = o.x * o.x + o.y * o.y - k * k * o.z * o.z;

    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0) {
        return false;
    }

    double sqrt_d = std::sqrt(discriminant);
    double t1 = (-b - sqrt_d) / (2 * a);
    double t2 = (-b + sqrt_d) / (2 * a);
    double temp_height = (height == 0) ? std::numeric_limits<double>::infinity() : height; 
    for (double candidate_t : {t1, t2}) {
        if (candidate_t < 0) {
            continue;
        }
        t = candidate_t;
        Math::Point3D hit = transformed_ray.origin + d * t;
        double h = (hit - apex).dot(axis.normalized());
        if (temp_height >= 0) {
            if (h >= 0 && h <= temp_height) {
                Math::Vector3D w = hit - apex;
                normal = Math::Vector3D(w.x, w.y, -k * k * w.z).normalized();
                return true;
            }
        } else {
            if (h <= 0 && h >= temp_height) {
                Math::Vector3D w = hit - apex;
                normal = Math::Vector3D(w.x, w.y, -k * k * w.z).normalized();
                return true;
            }
        }
    }
    return false;
}