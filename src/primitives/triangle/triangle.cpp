/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** cone.cpp
*/

#include "../../../include/Triangle.hpp"

/**
 * @brief Vérifie si un rayon intersecte le triangle.
 * @param ray Rayon testé.
 * @param t Distance à l'intersection (modifiée si collision détectée).
 * @param normal Normale du triangle à l'intersection.
 * @return true si le rayon touche le triangle, sinon false.
 * 
 * Cette méthode implémente *l'algorithme de Möller-Trumbore*, permettant de tester 
 * l'intersection d'un rayon avec un triangle à l'aide de produits vectoriels et scalaires.
 */
bool Triangle::hits(const RayTracer::Ray& ray, double &t, Math::Vector3D& normal) const 
{
    // Application des transformations
    RayTracer::Ray transformed_ray = ray;
    for (const auto& transform : transformations) {
        transformed_ray = transform->transform(transformed_ray);
    }
    
    // Définition des variables de calcul
    Math::Vector3D arêtes1 = sommet1 - sommet0;
    Math::Vector3D arêtes2 = sommet2 - sommet0;

    Math::Vector3D h = ray.direction.cross(arêtes2);
    double a = arêtes1.dot(h);
    
    if (fabs(a) < 1e-8) return false;

    double f = 1.0 / a;
    
    Math::Vector3D s = ray.origin - sommet0;

    double u = f * s.dot(h);

    if (u < 0.0 || u > 1.0) return false;

    Math::Vector3D q = s.cross(arêtes1);
    double v = f * ray.direction.dot(q);

    if (v < 0.0 || u + v > 1.0) return false;
    t = f * arêtes2.dot(q);
    if (t < 0) return false;

    normal = arêtes1.cross(arêtes2).normalized();
    return true;
    
}