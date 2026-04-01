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
 * @class Triangle
 * @brief Représente un triangle dans le raytracer.
 * 
 * Un triangle est défini par **trois sommets** (`sommet0`, `sommet1`, `sommet2`). 
 * Il peut être transformé par des opérations de rotation, translation ou mise à l'échelle.
 */
class Triangle : public APrimitive {
public:
    /**
     * @brief Premier sommet du triangle.
     */
    Math::Point3D sommet0;

    /**
     * @brief Deuxième sommet du triangle.
     */
    Math::Point3D sommet1;

    /**
     * @brief Troisième sommet du triangle.
     */
    Math::Point3D sommet2;

    /**
     * @brief Liste des transformations appliquées au triangle.
     */
    std::vector<std::unique_ptr<ITransform>> transformations;

    /**
     * @brief Constructeur du triangle.
     * @param v0 Premier sommet.
     * @param v1 Deuxième sommet.
     * @param v2 Troisième sommet.
     * @param color Couleur de la primitive.
     * @param transforms Liste optionnelle de transformations appliquées.
     */
    Triangle(const Math::Point3D &v0, const Math::Point3D &v1, const Math::Point3D &v2, 
             const Math::Vector3D& color, 
             const std::vector<std::unique_ptr<ITransform>>& transforms = {})
        : APrimitive(color), sommet0(v0), sommet1(v1), sommet2(v2) {
        for (const auto& t : transforms) {
            this->transformations.push_back(t->gets());
        }
    }

    /**
     * @brief Vérifie si un rayon intersecte le triangle.
     * @param ray Rayon testé.
     * @param t Distance à l'intersection (modifiée si collision détectée).
     * @param normal Normale du triangle à l'intersection.
     * @return `true` si le rayon touche le triangle, sinon `false`.
     */
    virtual bool hits(const RayTracer::Ray& ray, double& t, Math::Vector3D& normal) const override;

    /**
     * @brief Retourne la couleur du triangle.
     * @return Couleur sous forme d'un vecteur RGB.
     */
    virtual Math::Vector3D getColor() const override { return APrimitive::getColor(); }
};
