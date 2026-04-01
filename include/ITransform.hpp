/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** ITransform.hpp
*/

#pragma once
#include "Raytracer.hpp"
#include <memory>

/**
 * @class ITransform
 * @brief Interface pour les transformations appliquées aux rayons du raytracer.
 * 
 * Cette interface permet aux objets de modifier les rayons avant l'intersection avec les primitives.
 */
class ITransform {
    public:
        /**
         * @brief Destructeur virtuel pour permettre une suppression correcte des classes dérivées.
         */
        virtual ~ITransform() = default;

        /**
         * @brief Applique une transformation sur un rayon et retourne le rayon modifié.
         * @param ray Rayon d'entrée à transformer.
         * @return Rayon transformé.
         * 
         * Cette méthode est abstraite et doit être redéfinie dans les classes dérivées.
         */
        virtual RayTracer::Ray transform(const RayTracer::Ray& ray) const = 0;

        /**
         * @brief Retourne une copie unique de l'objet `ITransform`.
         * @return Un `std::unique_ptr<ITransform>` contenant la copie.
         */
        virtual std::unique_ptr<ITransform> gets() const = 0;
};
