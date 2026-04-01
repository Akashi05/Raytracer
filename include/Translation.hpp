/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** Translation.hpp
*/

#include "ITransform.hpp"
#include <memory>

/**
 * @class Translation
 * @brief Applique une transformation de translation sur un rayon.
 * 
 * Cette classe modifie la position du rayon sans affecter sa direction.
 */
class Translation : public ITransform {
    public:
        /**
         * @brief Vecteur de translation appliqué au rayon.
         */
        Math::Vector3D translation_vector;

        /**
         * @brief Constructeur de translation.
         * @param translation_vector Vecteur définissant le déplacement.
         */
        Translation(const Math::Vector3D& translation_vector) : translation_vector(translation_vector) {}

        /**
         * @brief Applique la transformation de translation sur un rayon.
         * @param ray Rayon d’entrée à transformer.
         * @return Rayon transformé après application de la translation.
         */
        RayTracer::Ray transform(const RayTracer::Ray& ray) const override;

        /**
         * @brief Retourne une copie unique de la transformation.
         * @return Un `std::unique_ptr<ITransform>` contenant la copie de `Translation`.
         */
        std::unique_ptr<ITransform> gets() const override {
            return std::make_unique<Translation>(*this);
        }
};
