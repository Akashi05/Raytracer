/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** plane.cpp
*/

#include "../../../include/Plane.hpp"

/**
 * @brief Constructeur du plan.
 * @param origin Point d'origine du plan.
 * @param normal Normale du plan (doit être unitaire).
 * @param color Couleur de la primitive.
 * @param transforms Liste optionnelle de transformations appliquées.
 */
Plane::Plane(const Math::Point3D& origin, const Math::Vector3D& normal, 
             const Math::Vector3D& color, 
             const std::vector<std::unique_ptr<ITransform>>& transforms)
    : APrimitive(color), _origin(origin), _normal(normal) {
    for (const auto& t : transforms) {
        this->transformations.push_back(t->gets());
    }
}

/**
 * @brief Vérifie si un rayon intersecte le plan.
 * @param ray Rayon testé.
 * @param t Distance à l'intersection (modifiée si collision détectée).
 * @param normal Normale du plan.
 * @return `true` si le rayon touche le plan, sinon `false`.
 * 
 * Cette méthode :
 * - Applique les transformations sur le rayon.
 * - Vérifie si le rayon est parallèle au plan (`denom` proche de zéro).
 * - Calcule l’intersection avec l’équation du plan.
 * - Ignore les intersections **derrière la caméra** (`t < 0`).
 */
bool Plane::hits(const RayTracer::Ray& ray, double& t, Math::Vector3D& normal) const {
    // Application des transformations
    RayTracer::Ray transformed_ray = ray;
    for (const auto& transform : transformations) {
        transformed_ray = transform->transform(transformed_ray);
    }

    // Calcul du dénominateur : vérifie si le rayon est parallèle au plan
    normal = _normal;
    double denom = _normal.dot(transformed_ray.direction);
    if (std::abs(denom) > 1e-6) { // Évite les erreurs de flottants
        Math::Vector3D origin_to_ray = _origin - transformed_ray.origin;
        t = origin_to_ray.dot(_normal) / denom;
        return t >= 0; // Ignore les intersections derrière la caméra
    }
    return false; // Pas d'intersection
}
