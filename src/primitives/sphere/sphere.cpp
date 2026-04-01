/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** sphere.cpp
*/

#include "../../../include/Sphere.hpp"

/**
 * @brief Vérifie si un rayon intersecte la sphère.
 * @param ray Rayon testé.
 * @param t Distance à l'intersection (modifiée si collision détectée).
 * @param normal Normale de la sphère à l'intersection.
 * @return `true` si le rayon touche la sphère, sinon `false`.
 * 
 * Cette méthode applique les **transformations** au rayon puis résout **l’équation quadratique** de la sphère :
 * `(x - cx)² + (y - cy)² + (z - cz)² = r²`. Le discriminant est utilisé pour déterminer l'existence d'une intersection.
 * Seules les valeurs `t` positives sont prises en compte, garantissant que l'intersection est visible depuis la caméra.
 */
bool Sphere::hits(const RayTracer::Ray& ray, double &t, Math::Vector3D& normal) const {
    // Application des transformations
    RayTracer::Ray transformed_ray = ray;
    for (const auto& transform : transformations) {
        transformed_ray = transform->transform(transformed_ray);
    }

    // Définition des variables pour l’équation quadratique
    Math::Vector3D new_origin = transformed_ray.origin - center;
    double a = transformed_ray.direction.dot(transformed_ray.direction);
    double b = 2 * new_origin.dot(transformed_ray.direction);
    double c = new_origin.dot(new_origin) - radius * radius;

    // Calcul du discriminant
    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0) {
        return false; // Pas d'intersection
    }

    // Calcul des racines
    t = (-b - std::sqrt(discriminant)) / (2 * a);
    if (t < 0) { // Vérifie que l'intersection est devant la caméra
        t = (-b + std::sqrt(discriminant)) / (2 * a);
        if (t < 0) {
            return false;
        }
    }

    // Calcul du point d'intersection et de la normale
    Math::Point3D intersection = transformed_ray.origin + transformed_ray.direction * t;
    normal = (intersection - center).normalized();
    
    return true;
}
