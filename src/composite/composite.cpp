/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** composite.cpp
*/

#include "../../include/Composite.hpp"

/**
 * @brief Ajoute une primitive au groupe Composite.
 * @param primitive Pointeur unique sur une primitive `IPrimitive` à ajouter.
 */
void Composite::add(std::unique_ptr<IPrimitive> primitive) {
    _primitives.push_back(std::move(primitive));
}

/**
 * @brief Vérifie si un rayon touche une des primitives du groupe.
 * @param ray Rayon testé.
 * @param t Distance à l'intersection la plus proche (modifiée en cas de collision).
 * @param normal Normale de la surface touchée.
 * @return `true` si une collision est détectée, sinon `false`.
 */
bool Composite::hits(const RayTracer::Ray& ray, double& t, Math::Vector3D& normal) const {
    bool hit = false;
    double min_t = 0;
    Math::Vector3D temp_normal;

    for (const auto& primitive : _primitives) {
        double temp_t;
        Math::Vector3D currentNormal;
        if (primitive->hits(ray, temp_t, currentNormal) && temp_t > 0) {
            if (!hit || temp_t < min_t) {
                hit = true;
                min_t = temp_t;
                temp_normal = currentNormal;
            }
        }
    }
    if (hit) {
        t = min_t;
        normal = temp_normal;
    }
    return hit;
}

/**
 * @brief Retourne la couleur du groupe Composite.
 * @return Couleur de la première primitive ou noir si aucune n'est présente.
 */
Math::Vector3D Composite::getColor() const {
    if (!_primitives.empty()) {
        return _primitives[0]->getColor();
    }
    return Math::Vector3D(0, 0, 0);
}
