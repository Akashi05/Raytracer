/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** Scene.cpp
*/

#include "../../include/Scene.hpp"

/**
 * @brief Vérifie si un rayon intersecte un objet de la scène.
 * @param ray Rayon testé.
 * @param intersection Point d'intersection le plus proche (modifié en cas de collision).
 * @param normal Normale de l'objet à l'intersection.
 * @param color Couleur de l'objet touché.
 * @return `true` si une intersection est détectée, sinon `false`.
 * 
 * Cette méthode parcourt toutes les primitives et trouve **l'intersection la plus proche**.
 */
bool Scene::intersection(const RayTracer::Ray& ray, Math::Point3D& intersection, 
                         Math::Vector3D& normal, Math::Vector3D& color) const {
    bool hit = false;
    Math::Vector3D hit_normal;
    Math::Vector3D hit_color;
    double last = 0;

    for (const auto& primitive : primitives) {
        double t;
        Math::Vector3D normal;
        if (primitive->hits(ray, t, normal) && t > 0) {
            if (!hit || t < last) {
                last = t;
                hit = true;
                hit_normal = normal;
                hit_color = primitive->getColor();
            }
        }
    }
    if (hit) {
        intersection = ray.origin + ray.direction * last;
        normal = hit_normal;
        color = hit_color;
    }
    return hit;
}

/**
 * @brief Vérifie si un point est dans l'ombre d'une lumière.
 * @param point Position du point à tester.
 * @param lightDir Direction de la lumière.
 * @return `true` si le point est dans l'ombre, sinon `false`.
 * 
 * Un **rayon d'ombre** est envoyé depuis le point légèrement décalé (`point + lightDir * 0.001`).
 * Si ce rayon touche une primitive, alors le point est **dans l'ombre**.
 */
bool Scene::inShadow(const Math::Point3D& point, const Math::Vector3D& lightDir) const {
    Math::Point3D origin = point + lightDir * 0.001;
    RayTracer::Ray shadowRay(origin, lightDir);
    double t;
    Math::Vector3D normal;

    for (const auto& primitive : primitives) {
        if (primitive->hits(shadowRay, t, normal)) {
            return true;
        }
    }
    return false;
}
