/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** ILight.hpp
*/

#pragma once

#include "Math.hpp"

class Scene;

/**
 * @class ILight
 * @brief Interface pour toutes les sources de lumière dans le raytracer.
 * 
 * Cette interface impose l'implémentation de `compute()` pour toutes les lumières,
 * permettant de calculer l'effet lumineux sur un point donné de la scène.
 */
class ILight {
    public:
        /**
         * @brief Destructeur virtuel pour garantir la bonne gestion mémoire des classes dérivées.
         */
        virtual ~ILight() = default;

        /**
         * @brief Calcule l'effet de la lumière sur un point donné.
         * @param point Position du point éclairé.
         * @param normal Normale de la surface au point.
         * @param color Couleur initiale du point avant illumination.
         * @param scene Scène contenant les objets et autres lumières.
         * @return Un vecteur 3D représentant la couleur finale du point après application de la lumière.
         * 
         * Cette méthode est **abstraite** et doit être redéfinie dans les classes dérivées.
         */
        virtual Math::Vector3D compute(const Math::Point3D& point,
                                       const Math::Vector3D& normal,
                                       Math::Vector3D& color,
                                       const Scene &scene) const = 0;
};
