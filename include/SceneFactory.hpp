/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** SceneFactory.hpp
*/

#pragma once

#include "Scene.hpp"
#include "parsing.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"
#include "Cylinder.hpp"
#include "Cone.hpp"
#include "Translation.hpp"
#include "Rotation.hpp"
#include "Triangle.hpp"
#include "Composite.hpp"

/**
 * @class SceneFactory
 * @brief Classe permettant de générer une scène à partir des données du parsing.
 * 
 * `SceneFactory` suit le **design pattern Factory** pour structurer et organiser 
 * la création d'une scène en ajoutant les différents objets et lumières.
 */
class SceneFactory {
    private:
        /**
         * @brief Configure la caméra de la scène.
         * @param scene Référence à la scène à modifier.
         * @param camera Configuration de la caméra à appliquer.
         */
        static void setCamera(Scene &scene, const CAMERA& camera);

        /**
         * @brief Ajoute une sphère à la scène.
         * @param scene Référence à la scène.
         * @param sphere Objet `SPHERE` à ajouter.
         */
        static void addSphere(Scene &scene, const SPHERE& sphere);

        /**
         * @brief Ajoute un plan à la scène.
         * @param scene Référence à la scène.
         * @param plane Objet `PLANE` à ajouter.
         */
        static void addPlane(Scene &scene, const PLANE& plane);

        /**
         * @brief Ajoute un cylindre à la scène.
         * @param scene Référence à la scène.
         * @param cylinder Objet `CYLINDER` à ajouter.
         */
        static void addCylinder(Scene &scene, const CYLINDER& cylinder);

        /**
         * @brief Ajoute un triangle à la scène.
         * @param scene Référence à la scène.
         * @param triangle Objet `TRIANGLE` à ajouter.
         */
        static void addTriangle(Scene &scene, const TRIANGLE& triangle);

        /**
         * @brief Ajoute un cône à la scène.
         * @param scene Référence à la scène.
         * @param cone Objet `CONE` à ajouter.
         */
        static void addCone(Scene &scene, const CONE& cone);

        /**
         * @brief Ajoute une source lumineuse à la scène.
         * @param scene Référence à la scène.
         * @param light Objet `LIGHT` à ajouter.
         */
        static void addLights(Scene &scene, const LIGHT& light);

        /**
         * @brief Ajoute un groupe d'objets à la scène.
         * @param scene Référence à la scène.
         * @param group Objet `GROUP` contenant plusieurs primitives.
         */
        static void addGroups(Scene &scene, const GROUP& group);

    public:
        /**
         * @brief Crée une scène à partir des données du parsing.
         * @param parser Objet `Parsing` contenant la configuration de la scène.
         * @return Une instance de `Scene` configurée.
         */
        static Scene createScene(const Parsing& parser);
};
