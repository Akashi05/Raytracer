/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** raytracer.hpp
*/

#pragma once
#include <iostream>
#include <cmath>
#include "Math.hpp"

namespace RayTracer {
    /**
 * @class Ray
 * @brief Représente un rayon utilisé pour tester les intersections dans le raytracer.
 */
    class Ray {
        public:
        /**
         * @brief Origine du rayon.
         */
            Math::Point3D origin;
            /**
         * @brief Direction du rayon.
         */
            Math::Vector3D direction;

            Ray() = default;
            /**
         * @brief Constructeur initialisant un rayon avec une origine et une direction.
         * @param origin Point d'origine du rayon.
         * @param direction Direction du rayon.
         */
            Ray(const Math::Point3D& origin, const Math::Vector3D& direction)
                : origin(origin), direction(direction) {}
    };

    /**
 * @class Rectangle3D
 * @brief Définit un rectangle dans l'espace tridimensionnel.
 */
    class Rectangle3D {
        public:
            Math::Point3D origin;
            Math::Vector3D bottom_side;
            Math::Vector3D left_side;

            Rectangle3D(const Math::Point3D& origin, const Math::Vector3D& bottom_side, const Math::Vector3D& left_side)
                : origin(origin), bottom_side(bottom_side), left_side(left_side) {}

            Math::Point3D pointAt(double u, double v) const {
                Math::Vector3D point_vec = bottom_side * u + left_side * v;
                return origin + point_vec;
            }
    };
    /**
 * @class Camera
 * @brief Modélise une caméra virtuelle dans le raytracer.
 */
    class Camera {
        private:
            Math::Point3D position;
            Math::Vector3D direction;
            double fov;
            int width;
            int height;
            double aspectRatio;

            /**
         * @brief Calcule la hauteur du plan de projection.
         * @return Hauteur du plan.
         */
            double calculatePlaneHeight() const {
                return 2.0 * std::tan(fov * M_PI / 360.0);
            }

            /**
         * @brief Calcule la largeur du plan de projection.
         * @return Largeur du plan.
         */
            double calculatePlaneWidth() const {
                return calculatePlaneHeight() * aspectRatio;
            }
            
            public:
            Camera(const Math::Point3D& pos, const Math::Vector3D& dir, double fovDeg, int w, int h)
            : position(pos), direction(dir.normalized()), fov(fovDeg), width(w), height(h),
            aspectRatio(static_cast<double>(width) / height) {}

            Ray generateRay(int x, int y) const {
                double aspectRatio = static_cast<double>(width) / height;
                double planeHeight = calculatePlaneHeight();
                double planeWidth = calculatePlaneWidth();

                double u = (2.0 * (x + 0.5) / width - 1.0) * (planeWidth / 2.0);
                double v = (1.0 - 2.0 * (y + 0.5) / height) * (planeHeight / 2.0);

                Math::Vector3D rayDir = Math::Vector3D(u, v, -1.0);
                rayDir = rayDir.normalized();

                return Ray(position, rayDir);
            }
            Math::Point3D getPosition() const { return position; }
            Math::Vector3D getDirection() const { return direction; }
            double getFov() const { return fov; }
            int getWidth() const { return width; }
            int getHeight() const { return height; }
        };
}

