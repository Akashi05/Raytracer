/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** cone.cpp
*/

#include "../../../include/Cylinder.hpp"

/**
 * @brief Vérifie si un rayon intersecte le cylindre.
 * @param ray Rayon testé.
 * @param t Distance à l'intersection (modifiée si collision détectée).
 * @param normal Normale du cylindre à l'intersection.
 * @return `true` si le rayon touche le cylindre, sinon `false`.
 * 
 * Cette méthode applique d'abord les **transformations** au rayon.
 * Elle résout ensuite **l'équation quadratique du cylindre** : `x² + z² = r²`.
 * L’intersection est validée seulement si elle **se situe dans la hauteur** définie (`ymin`, `ymax`).
 */
bool Cylinder::hits(const RayTracer::Ray& ray, double &t, Math::Vector3D& normal) const {
    // Application des transformations
    RayTracer::Ray transformed_ray = ray;
    for (const auto& transform : transformations) {
        transformed_ray = transform->transform(transformed_ray);
    }

    // Définition des coefficients quadratiques
    double A = transformed_ray.direction.x * transformed_ray.direction.x + 
               transformed_ray.direction.z * transformed_ray.direction.z;
    double B = 2 * (transformed_ray.origin.x * transformed_ray.direction.x + 
                    transformed_ray.origin.z * transformed_ray.direction.z);
    double C = transformed_ray.origin.x * transformed_ray.origin.x + 
               transformed_ray.origin.z * transformed_ray.origin.z - radius * radius;

    // Calcul du discriminant
    double delta = B * B - 4 * A * C;
    if (delta < 0) return false; // Pas d'intersection

    // Résolution des racines
    double t1 = (-B - sqrt(delta)) / (2 * A);
    double t2 = (-B + sqrt(delta)) / (2 * A);

    // Vérification de la hauteur de l'intersection
    double z1 = transformed_ray.origin.y + t1 * transformed_ray.direction.y;
    double z2 = transformed_ray.origin.y + t2 * transformed_ray.direction.y;

    double ymin = baseCenter.y - height / 2;
    double ymax = baseCenter.y + height / 2;

    bool valid_t1 = (z1 >= ymin && z1 <= ymax);
    bool valid_t2 = (z2 >= ymin && z2 <= ymax);

    if (!valid_t1 && !valid_t2) return false; // Intersection hors du cylindre

    // Sélection de la meilleure intersection
    t = (valid_t1 && valid_t2) ? std::min(t1, t2) : (valid_t1 ? t1 : t2);

    // Calcul du point d'intersection et de la normale
    Math::Point3D hitPoint = transformed_ray.origin + transformed_ray.direction * t;
    normal = Math::Vector3D(hitPoint.x, 0, hitPoint.z).normalized();
    
    return true;
}
