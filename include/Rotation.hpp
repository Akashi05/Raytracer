/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** Rotation.hpp
*/

#include "ITransform.hpp"
#include "Math.hpp"

/**
 * @class Rotation
 * @brief Applique une transformation de rotation sur un rayon.
 * 
 * Cette classe permet de faire tourner un rayon autour d'un axe spécifié
 * en utilisant une matrice de rotation.
 */
class Rotation : public ITransform {
    public:
        /**
         * @brief Vecteur définissant l'axe de rotation.
         */
        Math::Vector3D rotation_vector;

        /**
         * @brief Angle de rotation en degrés ou radians.
         */
        double angle;

        /**
         * @brief Matrice de transformation utilisée pour appliquer la rotation.
         */
        Math::Matrix rotation_matrix;

        /**
         * @brief Constructeur de la rotation.
         * @param rotation_vector Axe autour duquel la rotation s'effectue.
         * @param angle Angle de rotation en degrés ou radians.
         */
        Rotation(const Math::Vector3D& rotation_vector, double angle)
            : rotation_vector(rotation_vector.normalized()), angle(angle), 
              rotation_matrix(Math::Matrix::rotate(rotation_vector.normalized(), -angle)) {}

        /**
         * @brief Retourne une copie unique de la transformation.
         * @return Un `std::unique_ptr<ITransform>` contenant la copie de `Rotation`.
         */
        std::unique_ptr<ITransform> gets() const override {
            return std::make_unique<Rotation>(*this);
        }

        /**
         * @brief Applique la transformation de rotation sur un rayon.
         * @param ray Rayon d'entrée à transformer.
         * @return Rayon transformé après application de la rotation.
         */
        RayTracer::Ray transform(const RayTracer::Ray& ray) const override;
};
