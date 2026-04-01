/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** APrimitive.hpp
*/

#pragma once

#include "Math.hpp"
#include "Raytracer.hpp"
#include "IPrimitive.hpp"

/**
 * @class APrimitive
 * @brief Classe abstraite représentant une primitive géométrique dans le raytracer.
 * 
 * Cette classe sert de base pour toutes les primitives (`Sphere`, `Plane`, etc.).
 * Elle impose l'implémentation d'une méthode `hits()` pour gérer les collisions avec un rayon.
 */
class APrimitive : public IPrimitive {
    public:
    /**
         * @brief Couleur de la primitive.
         */
        Math::Vector3D color;
/**
         * @brief Constructeur de la primitive.
         * @param color Couleur de l'objet sous forme d'un vecteur RGB.
         */
        APrimitive(const Math::Vector3D& color) : color(color) {}
        /**
         * @brief Destructeur par défaut.
         */
        virtual ~APrimitive() = default;
        /**
         * @brief Vérifie si un rayon touche la primitive.
         * @param ray Rayon testé.
         * @param t Distance à l'intersection (modifiée en cas de collision).
         * @param normal Normale de l'objet à l'intersection.
         * @return `true` si une collision est détectée, sinon `false`.
         * 
         * Cette méthode est abstraite et doit être implémentée dans les classes dérivées.
         */
        virtual bool hits(const RayTracer::Ray& ray, double &t, Math::Vector3D& normal) const override = 0;
        /**
         * @brief Récupère la couleur de la primitive.
         * @return Couleur sous forme d'un vecteur RGB.
         */
        virtual Math::Vector3D getColor() const override { return color; }

};