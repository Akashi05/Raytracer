/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** math.hpp
*/

#ifndef MATH_HPP
#define MATH_HPP

#include <cmath>

namespace Math {
    /**
 * @class Vector3D
 * @brief Implémente un vecteur tridimensionnel avec opérations basiques.
 * 
 * Cette classe fournit des opérations utiles pour le calcul vectoriel,
 * comme la normalisation, le produit scalaire et le produit vectoriel.
 */
    class Vector3D {
    public:
        double x, y, z;  /**< Coordonnées du vecteur */

        Vector3D() : x(0.0), y(0.0), z(0.0) {}
        Vector3D(double x, double y, double z) : x(x), y(y), z(z) {}

        double length() const { return std::sqrt(x * x + y * y + z * z); }
        double dot(const Vector3D& other) const { return x * other.x + y * other.y + z * other.z; }
        Vector3D normalized() const { double len = length(); return len > 0 ? Vector3D(x / len, y / len, z / len) : *this; }
        
        Vector3D operator+(const Vector3D& other) const { return Vector3D(x + other.x, y + other.y, z + other.z); }
        Vector3D operator-(const Vector3D& other) const { return Vector3D(x - other.x, y - other.y, z - other.z); }
        Vector3D operator*(const Vector3D& other) const { return Vector3D(x * other.x, y * other.y, z * other.z); }
        Vector3D operator*(double scalar) const { return Vector3D(x * scalar, y * scalar, z * scalar); }
        Vector3D cross(const Vector3D& other) const {double cx = y * other.z - z * other.y;
            double cy = z * other.x - x * other.z;
            double cz = x * other.y - y * other.x;return Vector3D(cx, cy, cz);
        }
        double getX() const { return x; }
        double getY() const { return y; }
        double getZ() const { return z; }
    };  

/**
 * @class Point3D
 * @brief Représente un point dans l'espace tridimensionnel.
 */
    class Point3D {
        public:
            double x, y, z;

            Point3D() : x(0.0), y(0.0), z(0.0) {}
            Point3D(double x, double y, double z) : x(x), y(y), z(z) {}
            Vector3D operator-(const Point3D& other) const { return Vector3D(x - other.x, y - other.y, z - other.z); }
            Point3D operator+(const Vector3D& vec) const { return Point3D(x + vec.x, y + vec.y, z + vec.z); }
    };
/**
 * @class Matrix
 * @brief Représente une matrice de transformation 3x3.
 */
    class Matrix {
        public:
            double matrix[3][3];
            Matrix() {
                for (int i = 0; i < 3; i++)
                    for (int j = 0; j < 3; j++)
                        matrix[i][j] = (i == j) ? 1 : 0;
            }
            Vector3D operator*(const Vector3D& vector) const
            {
                return Vector3D(
                    matrix[0][0] * vector.x + matrix[0][1] * vector.y + matrix[0][2] * vector.z,
                    matrix[1][0] * vector.x + matrix[1][1] * vector.y + matrix[1][2] * vector.z,
                    matrix[2][0] * vector.x + matrix[2][1] * vector.y + matrix[2][2] * vector.z
                );
            }
            /**
     * @brief Génère une matrice de rotation autour d'un axe.
     * @param axe Axe de rotation.
     * @param angle Angle en radians.
     * @return Matrice de transformation pour la rotation.
     */
            static Matrix rotate(const Vector3D& axe, double angle)
            {
                double cos_angle = std::cos(angle);
                double sin_angle = std::sin(angle);
                double one_minus_cos = 1 - cos_angle;
                double x = axe.x;
                double y = axe.y;
                double z = axe.z;
                Matrix rotation_matrix;

                rotation_matrix.matrix[0][0] = one_minus_cos * x * x + cos_angle;
                rotation_matrix.matrix[0][1] = one_minus_cos * x * y - sin_angle * z;
                rotation_matrix.matrix[0][2] = one_minus_cos * x * z + sin_angle * y;
                rotation_matrix.matrix[1][0] = one_minus_cos * y * x + sin_angle * z;
                rotation_matrix.matrix[1][1] = one_minus_cos * y * y + cos_angle;
                rotation_matrix.matrix[1][2] = one_minus_cos * y * z - sin_angle * x;
                rotation_matrix.matrix[2][0] = one_minus_cos * z * x - sin_angle * y;
                rotation_matrix.matrix[2][1] = one_minus_cos * z * y + sin_angle * x;
                rotation_matrix.matrix[2][2] = one_minus_cos * z * z + cos_angle;
                return rotation_matrix;
            }
    };
}

#endif