/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** Scene.hpp
*/

#pragma once
#include "IPrimitive.hpp"
#include <vector>
#include <memory>
#include "DirectionalLight.hpp"
#include <SFML/Graphics.hpp>

/**
 * @class Scene
 * @brief Représente une scène contenant des objets, des lumières et une caméra.
 * 
 * Cette classe permet d'ajouter des objets et lumières, 
 * de détecter les intersections et de gérer les ombres.
 */
class Scene {
    public:
        /**
         * @brief Liste des objets présents dans la scène.
         */
        std::vector<std::unique_ptr<IPrimitive>> primitives;

        /**
         * @brief Liste des sources lumineuses.
         */
        std::vector<std::unique_ptr<ILight>> lights;

        /**
         * @brief Caméra utilisée pour capturer la scène.
         */
        RayTracer::Camera cam;

        /**
         * @brief Constructeur de la scène.
         * Initialise la caméra à `(0,0,0)` regardant vers `-Z` avec un `FOV` de `90°` et une résolution `800x600`.
         */
        Scene() : cam(Math::Point3D(0, 0, 0), Math::Vector3D(0, 0, -1), 90.0, 800, 600) {}

        /**
         * @brief Ajoute une primitive à la scène.
         * @param _primitive Objet `IPrimitive` à ajouter.
         */
        void add_primitive(std::unique_ptr<IPrimitive> _primitive) {
            primitives.push_back(std::move(_primitive));
        }

        /**
         * @brief Ajoute une source lumineuse à la scène.
         * @param _light Lumière `ILight` à ajouter.
         */
        void add_light(std::unique_ptr<ILight> _light) {
            lights.push_back(std::move(_light));
        }

        /**
         * @brief Vérifie si un rayon intersecte un objet de la scène.
         * @param ray Rayon testé.
         * @param intersection Point d'intersection (modifié en cas de collision).
         * @param normal Normale de l'objet à l'intersection.
         * @param color Couleur de l'objet touché.
         * @return `true` si une intersection est détectée, sinon `false`.
         */
        bool intersection(const RayTracer::Ray& ray, Math::Point3D& intersection, Math::Vector3D& normal, Math::Vector3D& color) const;

        /**
         * @brief Détermine si un point est dans l'ombre d'une source lumineuse.
         * @param point Position du point à tester.
         * @param lightDir Direction de la lumière.
         * @return `true` si le point est dans l'ombre, sinon `false`.
         */
        bool inShadow(const Math::Point3D& point, const Math::Vector3D& lightDir) const;
};
