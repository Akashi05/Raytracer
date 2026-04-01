/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** AmbientLight.cpp
*/

#include "../../include/AmbientLight.hpp"

/**
 * @brief Constructeur de la lumière ambiante.
 * @param multiplier Facteur d'intensité de la lumière ambiante.
 */
AmbientLight::AmbientLight(double multiplier) {
    _multiplier = multiplier;
}

/**
 * @brief Applique la lumière ambiante sur un point donné.
 * @param point Position du point éclairé (ignoré pour la lumière ambiante).
 * @param normal Normale de la surface au point (ignorée pour la lumière ambiante).
 * @param color Couleur originale de l'objet.
 * @param scene Scène contenant les objets et lumières (ignorée ici).
 * @return Couleur modifiée après application de la lumière ambiante.
 * 
 * La lumière ambiante est uniforme et **ne dépend pas de la position du point**.
 * Elle est simplement un **facteur multiplicatif** appliqué à la couleur.
 */
Math::Vector3D AmbientLight::compute(const Math::Point3D& point,
                                      const Math::Vector3D& normal,
                                      Math::Vector3D& color,
                                      const Scene &scene) const {
    (void)scene;
    (void)point;
    (void)normal;
    return color * _multiplier;
}
