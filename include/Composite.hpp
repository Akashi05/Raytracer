/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** Composite.hpp
*/

#ifndef COMPOSITE_HPP
    #define COMPOSITE_HPP

#include "APrimitive.hpp"
#include "Math.hpp"
#include <iostream>
#include <vector>
#include <memory>

/**
 * @class Composite
 * @brief Classe qui représente un groupe de primitives utilisant le design pattern Composite.
 * 
 * Cette classe permet de regrouper plusieurs objets `IPrimitive` dans une seule entité,
 * facilitant l'organisation et l'intersection des objets dans la scène.
 */
class Composite : public IPrimitive {
    private:

     /**
         * @brief Liste des primitives contenues dans cet objet composite.
         */
        std::vector<std::unique_ptr<IPrimitive>> _primitives;

    public:
    /**
         * @brief Constructeur par défaut.
         */
        Composite() = default;
        /**
         * @brief Ajoute une primitive à l'objet composite.
         * @param primitive Pointeur unique sur une primitive `IPrimitive` à ajouter.
         */
        void add(std::unique_ptr<IPrimitive> primitive);
        /**
         * @brief Vérifie si un rayon touche une des primitives du groupe.
         * @param ray Rayon testé.
         * @param t Distance à l'intersection (modifiée en cas de collision).
         * @param normal Normale de la surface touchée.
         * @return `true` si une collision est détectée, sinon `false`.
         */
        bool hits(const RayTracer::Ray& ray, double& t, Math::Vector3D& normal) const override;
        /**
         * @brief Retourne la couleur de l'objet composite.
         * @return Couleur sous forme d'un vecteur RGB.
         */
        Math::Vector3D getColor() const override;
};

#endif