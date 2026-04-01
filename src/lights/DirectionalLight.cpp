/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** DirectionalLight.cpp
*/

#include <iostream>
#include "../../include/DirectionalLight.hpp"
#include "../../include/Scene.hpp"

/**
 * @brief Constructeur de la lumière directionnelle.
 * @param direction Vecteur définissant la direction de la lumière.
 * @param diffuse Intensité de la lumière diffuse.
 */
DirectionalLight::DirectionalLight(Math::Vector3D direction, double diffuse, Math::Vector3D color) {
    _diffuse = diffuse;
    _direction = direction;
    _color = color;
}

/**
 * @brief Applique un facteur d'intensité à la couleur de l'objet.
 * @param color Couleur originale de l'objet.
 * @param intensity Intensité lumineuse appliquée.
 * @return Couleur ajustée selon l'intensité.
 */
Math::Vector3D finalColor(Math::Vector3D& color, double &intensity, const Math::Vector3D& lightColor) {
    double r = color.x * lightColor.x * intensity;
    double g = color.y * lightColor.y * intensity;
    double b = color.z * lightColor.z * intensity;

    if (r < 0) r = 0;
    if (g < 0) g = 0;
    if (b < 0) b = 0;

    return Math::Vector3D(r, g, b);
}

/**
 * @brief Calcule l'effet de la lumière directionnelle sur un point donné.
 * @param point Position du point éclairé.
 * @param normal Normale de la surface au point.
 * @param color Couleur initiale du point.
 * @param scene Scène contenant les objets et lumières.
 * @return Couleur finale après application de la lumière.
 * 
 * Cette méthode :
 * - Normalise la direction de la lumière et la normale de l'objet.
 * - Calcule l'intensité lumineuse en fonction du produit scalaire.
 * - Vérifie si le point est dans l'ombre (`inShadow()`).
 * - Ajuste la couleur de l'objet en fonction de l'intensité.
 */
Math::Vector3D DirectionalLight::compute(const Math::Point3D& point,
                                         const Math::Vector3D& normal,
                                         Math::Vector3D& color,
                                         const Scene &scene) const {
    Math::Vector3D lightDir = (_direction * -1).normalized();
    Math::Vector3D norm = normal.normalized();
    double diff = lightDir.dot(norm);
    double intensity;

    // Vérification de l'ombre
    if (scene.inShadow(point, lightDir))
        return color;

    if (diff < 0)
        diff = 0;
    intensity = _diffuse * diff;

    return color + finalColor(color, intensity, _color);
}

//exemple d'utilisation
// Math::Vector3D lightDirection(1.0, -1.0, 0.0);
// double diffuseIntensity = 0.8;
// Math::Vector3D lightColor(1.0, 0.5, 0.5); // Lumière rougeâtre

// DirectionalLight redLight(lightDirection, diffuseIntensity, lightColor);