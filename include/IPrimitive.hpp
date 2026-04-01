/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** IPrimitive.hpp
*/

#pragma once
#include "Math.hpp"
#include "Raytracer.hpp"

/**
 * @class IPrimitive
 * @brief Interface pour toutes les primitives géométriques du raytracer.
 * 
 * Cette interface impose l'implémentation de `hits()` et `getColor()` 
 * pour les primitives comme les sphères, plans, cônes et cylindres.
 */
class IPrimitive {
    public:
        /**
         * @brief Destructeur virtuel pour assurer la suppression correcte des primitives dérivées.
         */
        virtual ~IPrimitive() = default;

        /**
         * @brief Vérifie si un rayon intersecte la primitive.
         * @param ray Rayon testé.
         * @param t Distance à l'intersection (modifiée si collision détectée).
         * @param normal Normale de l'objet à l'intersection.
         * @return `true` si le rayon touche la primitive, sinon `false`.
         * 
         * Cette méthode est **abstraite** et doit être redéfinie par les classes dérivées.
         */
        virtual bool hits(const RayTracer::Ray& ray, double &t, Math::Vector3D& normal) const = 0;

        /**
         * @brief Retourne la couleur de la primitive.
         * @return Couleur sous forme d'un vecteur RGB.
         */
        virtual Math::Vector3D getColor() const = 0;
};
