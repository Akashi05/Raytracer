/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** Cone.hpp
*/

#pragma once
#include "APrimitive.hpp"
#include <vector>
#include <memory>
#include "ITransform.hpp"
#include "Math.hpp"

/**
 * @class Cone
 * @brief Modélise un cône dans la scène du raytracer.
 * 
 * Un cône est défini par son sommet (`apex`), son axe (`axis`), son angle d'ouverture (`angle`),
 * sa hauteur (`height`) et une liste de transformations (`transformations`).
 */

class Cone : public APrimitive {
public:
/**
     * @brief Sommet du cône.
     */
    Math::Point3D apex;
    /**
     * @brief Axe du cône (direction normalisée).
     */
    Math::Vector3D axis;
    /**
     * @brief Angle d'ouverture du cône en degrés.
     */
    double angle;
    /**
     * @brief Hauteur du cône.
     */
    double height;
    /**
     * @brief Liste des transformations appliquées à cette primitive.
     */
    std::vector<std::unique_ptr<ITransform>> transformations;
    /**
     * @brief Constructeur du cône.
     * @param apex Position du sommet du cône.
     * @param axis Direction de l'axe du cône (sera normalisée).
     * @param angle Angle d'ouverture du cône en degrés.
     * @param height Hauteur du cône.
     * @param color Couleur de la primitive.
     * @param transforms Liste optionnelle de transformations appliquées.
     */
    Cone(const Math::Point3D& apex, const Math::Vector3D& axis, double angle, double height, const Math::Vector3D& color, const std::vector<std::unique_ptr<ITransform>>& transforms = {})
        : APrimitive(color), apex(apex), axis(axis.normalized()), angle(angle), height(height) {
        for (const auto& t : transforms) {
            this->transformations.push_back(t->gets());
        }
    }
    /**
     * @brief Détermine si un rayon intersecte le cône.
     * @param ray Rayon testé.
     * @param t Distance à l'intersection (modifiée si intersection détectée).
     * @param normal Normale de l'objet à l'intersection.
     * @return `true` si le rayon touche le cône, sinon `false`.
     */
    virtual bool hits(const RayTracer::Ray& ray, double& t, Math::Vector3D& normal) const override;
    /**
     * @brief Retourne la couleur du cône.
     * @return Couleur sous forme d'un vecteur RGB.
     */
    virtual Math::Vector3D getColor() const override { return APrimitive::getColor(); }
};