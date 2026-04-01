/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** AmbientLight.hpp
*/

#pragma once

#include "ILight.hpp"

/**
 * @class AmbientLight
 * @brief Modélise une lumière ambiante dans la scène.
 * 
 * La lumière ambiante est une lumière uniforme qui éclaire tous les objets
 * indépendamment de leur position et orientation. Elle est utilisée pour éviter
 * que les parties non éclairées d'une scène soient complètement noires.
 */
class AmbientLight : public ILight {
    public:
    /**
         * @brief Facteur d'intensité de la lumière ambiante.
         * Plus la valeur est grande, plus la lumière ambiante est forte.
         */
        double _multiplier;
        /**
         * @brief Constructeur de la lumière ambiante.
         * @param multiplier Intensité de la lumière ambiante (entre 0 et 1).
         */
        AmbientLight(double multiplier);
        /**
         * @brief Destructeur par défaut.
         */
        ~AmbientLight() = default;
        /**
         * @brief Calcule l'effet de la lumière ambiante sur un point donné.
         * @param point Position du point éclairé.
         * @param normal Normale de la surface au point.
         * @param color Couleur du point.
         * @param scene Scène contenant les objets et lumières.
         * @return Un vecteur 3D représentant la couleur finale après application de la lumière ambiante.
         */
        Math::Vector3D compute(const Math::Point3D& point,
                               const Math::Vector3D& normal,
                               Math::Vector3D& color,
                               const Scene &scene) const override;

};