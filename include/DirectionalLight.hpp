/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** DirectionalLight.hpp
*/

#pragma once

#include "AmbientLight.hpp"

/**
 * @class DirectionalLight
 * @brief Implémente une lumière directionnelle dans le raytracer.
 * 
 * Une lumière directionnelle projette une lumière uniforme dans une direction donnée,
 * sans point de source spécifique (comme le soleil).
 */
class DirectionalLight : public ILight
{
    public:
        /**
         * @brief Intensité de la lumière diffuse.
         */
        double _diffuse;

        /**
         * @brief Direction de la lumière (vecteur unitaire).
         */
        Math::Vector3D _direction;
        Math::Vector3D _color;

        /**
         * @brief Constructeur de la lumière directionnelle.
         * @param direction Vecteur définissant la direction de la lumière.
         * @param diffuse Intensité de la lumière diffuse.
         */
        DirectionalLight(Math::Vector3D direction, double diffuse, Math::Vector3D color);

        /**
         * @brief Destructeur par défaut.
         */
        ~DirectionalLight() = default;

        /**
         * @brief Calcule l'effet de la lumière directionnelle sur un point donné.
         * @param point Position du point éclairé.
         * @param normal Normale de la surface au point.
         * @param color Couleur du point.
         * @param scene Scène contenant les objets et lumières.
         * @return Un vecteur 3D représentant la couleur finale après application de la lumière.
         */
        Math::Vector3D compute(const Math::Point3D& point,
                               const Math::Vector3D& normal,
                               Math::Vector3D& color,
                               const Scene &scene) const override;
};
