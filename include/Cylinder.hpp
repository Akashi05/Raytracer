/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** Cylinder.hpp
*/

#pragma once
#include "Raytracer.hpp"
#include "APrimitive.hpp"
#include "ITransform.hpp"
#include <iostream>
#include "Math.hpp"
#include <memory>
#include <vector>

/**
 * @class Cylinder
 * @brief Modélise un cylindre dans la scène du raytracer.
 * 
 * Un cylindre est défini par son centre de base (`baseCenter`), son rayon (`radius`),
 * sa hauteur (`height`) et une liste de transformations (`transformations`).
 */
class Cylinder : public APrimitive {
public:
/**
     * @brief Centre de la base du cylindre.
     */
    Math::Point3D baseCenter;
    /**
     * @brief Rayon du cylindre.
     */
    double radius;
    /**
     * @brief Hauteur du cylindre.
     */
    double height;
    /**
     * @brief Liste des transformations appliquées à cette primitive.
     */
    std::vector<std::unique_ptr<ITransform>> transformations;
    /**
     * @brief Constructeur du cylindre.
     * @param baseCenter Centre de la base du cylindre.
     * @param radius Rayon du cylindre.
     * @param height Hauteur du cylindre.
     * @param color Couleur de la primitive.
     * @param transforms Liste optionnelle de transformations appliquées.
     */
    Cylinder(const Math::Point3D& baseCenter, double radius, double height, const Math::Vector3D& color, const std::vector<std::unique_ptr<ITransform>>& transforms = {})
        : APrimitive(color), baseCenter(baseCenter), radius(radius), height(height) {
        for (const auto& t : transforms) {
            this->transformations.push_back(t->gets());
        }
    }
    /**
     * @brief Détermine si un rayon intersecte le cylindre.
     * @param ray Rayon testé.
     * @param t Distance à l'intersection (modifiée si intersection détectée).
     * @param normal Normale de l'objet à l'intersection.
     * @return `true` si le rayon touche le cylindre, sinon `false`.
     */
    virtual bool hits(const RayTracer::Ray& ray, double& t, Math::Vector3D& normal) const override;
    /**
     * @brief Retourne la couleur du cylindre.
     * @return Couleur sous forme d'un vecteur RGB.
     */
    virtual Math::Vector3D getColor() const override { return APrimitive::getColor(); }
};