/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** Sphere.hpp
*/

#pragma once
#include "APrimitive.hpp"
#include "Raytracer.hpp"
#include <vector>
#include <memory>
#include "ITransform.hpp"

/**
 * @class Sphere
 * @brief Représente une sphère dans le raytracer.
 * 
 * Une sphère est définie par un **centre** et un **rayon**. Elle peut être transformée 
 * par des opérations de translation et de rotation.
 */
class Sphere : public APrimitive {
public:
    /**
     * @brief Centre de la sphère.
     */
    Math::Point3D center;

    /**
     * @brief Rayon de la sphère.
     */
    double radius;

    /**
     * @brief Liste des transformations appliquées à la sphère.
     */
    std::vector<std::unique_ptr<ITransform>> transformations;

    /**
     * @brief Constructeur de la sphère.
     * @param center Centre de la sphère.
     * @param radius Rayon de la sphère.
     * @param color Couleur de la primitive.
     * @param translation Vecteur de translation (optionnel, par défaut `(0,0,0)`).
     * @param transforms Liste optionnelle de transformations appliquées.
     */
    Sphere(const Math::Point3D& center, double radius, const Math::Vector3D& color, 
           const Math::Vector3D& translation = Math::Vector3D(0, 0, 0), 
           const std::vector<std::unique_ptr<ITransform>>& transforms = {})
        : APrimitive(color), center(center), radius(radius) {
        for (const auto& t : transforms) {
            this->transformations.push_back(t->gets());
        }
    }

    /**
     * @brief Vérifie si un rayon intersecte la sphère.
     * @param ray Rayon testé.
     * @param t Distance à l'intersection (modifiée si collision détectée).
     * @param normal Normale de la sphère à l'intersection.
     * @return `true` si le rayon touche la sphère, sinon `false`.
     */
    virtual bool hits(const RayTracer::Ray& ray, double& t, Math::Vector3D& normal) const override;

    /**
     * @brief Retourne la couleur de la sphère.
     * @return Couleur sous forme d'un vecteur RGB.
     */
    virtual Math::Vector3D getColor() const override { return APrimitive::getColor(); }
};
