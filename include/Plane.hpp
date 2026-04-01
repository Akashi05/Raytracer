/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** Plane.hpp
*/

#pragma once
#include "APrimitive.hpp"
#include "Raytracer.hpp"
#include <vector>
#include <memory>
#include "ITransform.hpp"

/**
 * @class Plane
 * @brief Modélise un plan infini dans la scène du raytracer.
 * 
 * Un plan est défini par un **point d'origine** (`_origin`) et une **normale** (`_normal`).
 * Il est principalement utilisé pour représenter **sols, murs ou grandes surfaces**.
 */
class Plane : public APrimitive {
public:
    /**
     * @brief Point d'origine du plan.
     */
    Math::Point3D _origin;

    /**
     * @brief Normale du plan (définit son orientation).
     */
    Math::Vector3D _normal;

    /**
     * @brief Liste des transformations appliquées à ce plan.
     */
    std::vector<std::unique_ptr<ITransform>> transformations;

    /**
     * @brief Constructeur du plan.
     * @param origin Point d'origine du plan.
     * @param normal Normale du plan (doit être normalisée).
     * @param color Couleur de la primitive.
     * @param transforms Liste optionnelle de transformations appliquées.
     */
    Plane(const Math::Point3D& origin, const Math::Vector3D& normal, const Math::Vector3D& color, 
          const std::vector<std::unique_ptr<ITransform>>& transforms = {});

    /**
     * @brief Détermine si un rayon intersecte le plan.
     * @param ray Rayon testé.
     * @param t Distance à l'intersection (modifiée si collision détectée).
     * @param normal Normale du plan à l'intersection.
     * @return `true` si le rayon touche le plan, sinon `false`.
     */
    virtual bool hits(const RayTracer::Ray& ray, double& t, Math::Vector3D& normal) const override;

    /**
     * @brief Retourne la couleur du plan.
     * @return Couleur sous forme d'un vecteur RGB.
     */
    virtual Math::Vector3D getColor() const override { return APrimitive::getColor(); }
};
