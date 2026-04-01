#include "../../include/parsing.hpp"
#include <iostream>
#include <libconfig.h++>

using namespace libconfig;

/**
 * @brief Constructeur de la classe Parsing.
 * @param filename Nom du fichier de configuration à analyser.
 */
Parsing::Parsing(const std::string& filename) : filename(filename) {}

/**
 * @brief Destructeur par défaut.
*/
Parsing::~Parsing() = default;

/**
 * @brief Analyse un vecteur 3D à partir d'un `Setting`.
 * @param setting Le `Setting` contenant les données du vecteur.
 * @return Un objet `Vector3` avec les coordonnées récupérées.
 * @throws std::runtime_error Si le format est invalide (absence de `x`, `y` ou `z`).
 */
Vector3 Parsing::parseVector(const Setting& setting) const
{
    Vector3 v;

    if (!setting.exists("x") || !setting.exists("y") || !setting.exists("z")) {
        throw std::runtime_error("Invalid Vector format");
    }
    setting.lookupValue("x", v.x);
    setting.lookupValue("y", v.y);
    setting.lookupValue("z", v.z);
    return v;
}

/**
 * @brief Analyse une couleur RGB à partir d'un `Setting`.
 * @param setting Le `Setting` contenant les données de couleur.
 * @return Un objet `Color` avec les valeurs `r`, `g`, `b` récupérées.
 * @throws std::runtime_error Si le format est invalide (absence de `r`, `g` ou `b`).
 */
Color Parsing::parseColor(const Setting& setting) const
{
    Color c;

    if (!setting.exists("r") || !setting.exists("g") || !setting.exists("b")) {
        throw std::runtime_error("Invalid Vector format");
    }
    setting.lookupValue("r", c.r);
    setting.lookupValue("g", c.g);
    setting.lookupValue("b", c.b);
    return c;
}

/**
 * @brief Analyse une résolution d'image à partir d'un `Setting`.
 * @param setting Le `Setting` contenant les dimensions de la résolution.
 * @return Un objet `Resol` avec `width` et `height` récupérés.
 * @throws std::runtime_error Si le format est invalide (absence de `width` ou `height`).
 */
Resol Parsing::parseResol(const libconfig::Setting& setting) const
{
    Resol R;

    if (!setting.exists("width") || !setting.exists("height")) {
        throw std::runtime_error("Invalid resolution format");
    }
    setting.lookupValue("width", R.width);
    setting.lookupValue("height", R.height);
    return R;
}

/**
 * @brief Parse le fichier de configuration et extrait tous les paramètres de la scène.
 * @return `true` si le parsing est réussi, `false` en cas d'erreur.
 * @throws std::runtime_error Si une section essentielle est manquante ou invalide.
 *
 * Cette fonction :
 * - Charge le fichier avec `libconfig++`.
 * - Vérifie l'existence des sections (`camera`, `primitives`, `lights`).
 * - Extrait la configuration de la caméra.
 * - Parse les différentes primitives (`spheres`, `planes`, `cones`, `cylinders`, `triangles`).
 * - Gère les groupes d'objets et leurs transformations.
 * - Initialise la configuration des lumières.
 */
bool Parsing::parseConfig()
{
    try {
        cfg.readFile(filename.c_str());
    } catch (const FileIOException& fioex) {
        std::cerr << "Erreur : Impossible d'ouvrir le fichier " << filename << std::endl;
        return false;
    } catch (const ParseException& pex) {
        std::cerr << "Erreur de parsing au niveau " << pex.getLine() << ": " << pex.getError() << std::endl;
        return false;
    }

    try {
        if (!cfg.exists("camera")) {
            throw std::runtime_error("Camera section missing");
        } 
        Setting& cameraConfig = cfg.lookup("camera");
        _camera.resol = parseResol(cameraConfig["resolution"]);
        _camera.position = parseVector(cameraConfig["position"]);
        cameraConfig.lookupValue("fieldOfView", _camera.fov);
        if (cameraConfig.exists("rotation")) {
            _camera.rotation = parseVector(cameraConfig["rotation"]["axis"]);
            cameraConfig["rotation"].lookupValue("angle", _camera.angle);
        } else {
            _camera.rotation = {0, 0, 0};
            _camera.angle = 0;
        }
        if (cameraConfig.exists("translation")) {
            _camera.translation = parseVector(cameraConfig["translation"]);
        } else {
            _camera.translation = {0, 0, 0};
        }

        if (cfg.exists("primitives.spheres")) {
            Setting& sphereConfig = cfg.lookup("primitives.spheres");
            for (int i = 0; i < sphereConfig.getLength(); i++) {
                SPHERE s;
                s.position = parseVector(sphereConfig[i]["position"]);
                sphereConfig[i].lookupValue("r", s.radius);
                s.color = parseColor(sphereConfig[i]["color"]);
                if (sphereConfig[i].exists("translation")) {
                    s.translation = parseVector(sphereConfig[i]["translation"]);
                } else {
                    s.translation = {0, 0, 0};
                }
                if (sphereConfig[i].exists("rotation")) {
                    s.rotation = parseVector(sphereConfig[i]["rotation"]["axis"]);
                    sphereConfig[i]["rotation"].lookupValue("angle", s.angle);
                } else {
                    s.rotation = {0, 0, 0};
                    s.angle = 0;
                }
                _spheres.push_back(s);
            }
        }

        if (cfg.exists("primitives.planes")) {
            Setting& planeConfig = cfg.lookup("primitives.planes");
            for (int i = 0; i < planeConfig.getLength(); i++) {
                PLANE p;
                p.position = parseVector(planeConfig[i]["point"]);
                p.normal = parseVector(planeConfig[i]["normal"]);
                p.color = parseColor(planeConfig[i]["color"]);
                if (planeConfig[i].exists("translation")) {
                    p.translation = parseVector(planeConfig[i]["translation"]);
                } else {
                    p.translation = {0, 0, 0};
                }
                if (planeConfig[i].exists("rotation")) {
                    p.rotation = parseVector(planeConfig[i]["rotation"]["axis"]);
                    planeConfig[i]["rotation"].lookupValue("angle", p.angle);
                } else {
                    p.rotation = {0, 0, 0};
                    p.angle = 0;
                }
                _planes.push_back(p);
            }
        }

        if (cfg.exists("primitives.cones")) {
            Setting& coneConfig = cfg.lookup("primitives.cones");
            for (int i = 0; i < coneConfig.getLength(); i++) {
                CONE c;
                c.apex = parseVector(coneConfig[i]["apex"]);
                c.axis = parseVector(coneConfig[i]["axis"]);
                coneConfig[i].lookupValue("angle", c.angle);
                coneConfig[i].lookupValue("height", c.height);
                c.color = parseColor(coneConfig[i]["color"]);
                if (coneConfig[i].exists("translation")) {
                    c.translation = parseVector(coneConfig[i]["translation"]);
                } else {
                    c.translation = {0, 0, 0};
                }
                if (coneConfig[i].exists("rotation")) {
                    c.rotation = parseVector(coneConfig[i]["rotation"]["axis"]);
                    coneConfig[i]["rotation"].lookupValue("angle", c.angles);
                } else {
                    c.rotation = {0, 0, 0};
                    c.angles = 0;
                }
                _cones.push_back(c);
            }
        }

        if (cfg.exists("primitives.cylinders")) {
            Setting& cylConfig = cfg.lookup("primitives.cylinders");
            for (int i = 0; i < cylConfig.getLength(); i++) {
                CYLINDER cy;
                cy.base = parseVector(cylConfig[i]["base"]);
                cy.axis = parseVector(cylConfig[i]["axis"]);
                cylConfig[i].lookupValue("radius", cy.radius);
                cylConfig[i].lookupValue("height", cy.height);
                cy.color = parseColor(cylConfig[i]["color"]);
                if (cylConfig[i].exists("translation")) {
                    cy.translation = parseVector(cylConfig[i]["translation"]);
                } else {
                    cy.translation = {0, 0, 0};
                }
                if (cylConfig[i].exists("rotation")) {
                    cy.rotation = parseVector(cylConfig[i]["rotation"]["axis"]);
                    cylConfig[i]["rotation"].lookupValue("angle", cy.angle);
                } else {
                    cy.rotation = {0, 0, 0};
                    cy.angle = 0;
                }
                _cylinders.push_back(cy);
            }
        }

        if (cfg.exists("primitives.triangles")) {
            Setting& trConfig = cfg.lookup("primitives.triangles");
            for (int i = 0; i < trConfig.getLength(); i++) {
                TRIANGLE tr;
                tr.base = parseVector(trConfig[i]["base"]);
                tr.org = parseVector(trConfig[i]["org"]);
                tr.sommet1 = parseVector(trConfig[i]["sommet1"]);
                tr.sommet2 = parseVector(trConfig[i]["sommet2"]);
                tr.sommet3 = parseVector(trConfig[i]["sommet3"]);
                tr.color = parseColor(trConfig[i]["color"]);
                if (trConfig[i].exists("translation")) {
                    tr.translation = parseVector(trConfig[i]["translation"]);
                } else {
                    tr.translation = {0, 0, 0};
                }
                if (trConfig[i].exists("rotation")) {
                    tr.rotation = parseVector(trConfig[i]["rotation"]["axis"]);
                    trConfig[i]["rotation"].lookupValue("angle", tr.angle);
                } else {
                    tr.rotation = {0, 0, 0};
                    tr.angle = 0;
                }
                _triangles.push_back(tr);
            }
        }

        if (cfg.exists("primitives.groups")) {
            Setting& groupsConfig = cfg.lookup("primitives.groups");
            for (int i = 0; i < groupsConfig.getLength(); i++) {
                GROUP group;
                if (groupsConfig[i].exists("translation"))
                    group.translation = parseVector(groupsConfig[i]["translation"]);
                else
                    group.translation = {0, 0, 0};
                if (groupsConfig[i].exists("rotation")) {
                    group.rotation = parseVector(groupsConfig[i]["rotation"]["axis"]);
                    groupsConfig[i]["rotation"].lookupValue("angle", group.angle);
                } else {
                group.rotation = {0, 0, 0};
                group.angle = 0.0f;
                }

                if (groupsConfig[i].exists("spheres")) {
                    Setting& spheresSetting = groupsConfig[i]["spheres"];
                    for (int j = 0; j < spheresSetting.getLength(); j++) {
                        SPHERE s;
                        s.position = parseVector(spheresSetting[j]["center"]);
                        spheresSetting[j].lookupValue("radius", s.radius);
                        s.color = parseColor(spheresSetting[j]["color"]);
                        if (spheresSetting[j].exists("translation"))
                            s.translation = parseVector(spheresSetting[j]["translation"]);
                        else
                            s.translation = {0, 0, 0};
                        if (spheresSetting[j].exists("rotation")) {
                            s.rotation = parseVector(spheresSetting[j]["rotation"]["axis"]);
                            spheresSetting[j]["rotation"].lookupValue("angle", s.angle);
                        } else {
                            s.rotation = {0, 0, 0};
                            s.angle = 0;
                        }
                        group.spheres.push_back(s);
                    }
                }

                if (groupsConfig[i].exists("planes")) {
                    Setting& planesSetting = groupsConfig[i]["planes"];
                    for (int j = 0; j < planesSetting.getLength(); j++) {
                        PLANE p;
                        p.position = parseVector(planesSetting[j]["point"]);
                        p.normal = parseVector(planesSetting[j]["normal"]);
                        p.color = parseColor(planesSetting[j]["color"]);
                        if (planesSetting[j].exists("translation"))
                            p.translation = parseVector(planesSetting[j]["translation"]);
                        else
                            p.translation = {0, 0, 0};
                        if (planesSetting[j].exists("rotation")) {
                            p.rotation = parseVector(planesSetting[j]["rotation"]["axis"]);
                            planesSetting[j]["rotation"].lookupValue("angle", p.angle);
                        } else {
                            p.rotation = {0, 0, 0};
                            p.angle = 0;
                        }
                        group.planes.push_back(p);
                    }
                }

                if (groupsConfig[i].exists("cones")) {
                    Setting& conesSetting = groupsConfig[i]["cones"];
                    for (int j = 0; j < conesSetting.getLength(); j++) {
                        CONE c;
                        c.apex = parseVector(conesSetting[j]["apex"]);
                        c.axis = parseVector(conesSetting[j]["axis"]);
                        conesSetting[j].lookupValue("angle", c.angle);
                        conesSetting[j].lookupValue("height", c.height);
                        c.color = parseColor(conesSetting[j]["color"]);
                        if (conesSetting[j].exists("translation"))
                            c.translation = parseVector(conesSetting[j]["translation"]);
                        else
                            c.translation = {0, 0, 0};
                        if (conesSetting[j].exists("rotation")) {
                            c.rotation = parseVector(conesSetting[j]["rotation"]["axis"]);
                            conesSetting[j]["rotation"].lookupValue("angle", c.angles);
                        } else {
                            c.rotation = {0, 0, 0};
                            c.angles = 0;
                        }
                        group.cones.push_back(c);
                    }
                }

                if (groupsConfig[i].exists("cylinders")) {
                    Setting& cylindersSetting = groupsConfig[i]["cylinders"];
                    for (int j = 0; j < cylindersSetting.getLength(); j++) {
                        CYLINDER c;
                        c.base = parseVector(cylindersSetting[j]["base"]);
                        c.axis = parseVector(cylindersSetting[j]["axis"]);
                        cylindersSetting[j].lookupValue("radius", c.radius);
                        cylindersSetting[j].lookupValue("height", c.height);
                        c.color = parseColor(cylindersSetting[j]["color"]);
                        if (cylindersSetting[j].exists("translation"))
                            c.translation = parseVector(cylindersSetting[j]["translation"]);
                        else
                            c.translation = {0, 0, 0};
                        if (cylindersSetting[j].exists("rotation")) {
                            c.rotation = parseVector(cylindersSetting[j]["rotation"]["axis"]);
                            cylindersSetting[j]["rotation"].lookupValue("angle", c.angle);
                        } else {
                            c.rotation = {0, 0, 0};
                            c.angle = 0;
                        }
                    group.cylinders.push_back(c);
                    }
                }

                if (groupsConfig[i].exists("triangles")) {
                    Setting& trianglesSetting = groupsConfig[i]["triangles"];
                    for (int j = 0; j < trianglesSetting.getLength(); j++) {
                        TRIANGLE t;
                        t.base = parseVector(trianglesSetting[j]["base"]);
                        t.org = parseVector(trianglesSetting[j]["org"]);
                        t.sommet1 = parseVector(trianglesSetting[j]["sommet1"]);
                        t.sommet2 = parseVector(trianglesSetting[j]["sommet2"]);
                        t.sommet3 = parseVector(trianglesSetting[j]["sommet3"]);
                        t.color = parseColor(trianglesSetting[j]["color"]);
                        if (trianglesSetting[j].exists("translation"))
                            t.translation = parseVector(trianglesSetting[j]["translation"]);
                        else
                            t.translation = {0, 0, 0};
                        if (trianglesSetting[j].exists("rotation")) {
                            t.rotation = parseVector(trianglesSetting[j]["rotation"]["axis"]);
                            trianglesSetting[j]["rotation"].lookupValue("angle", t.angle);
                        } else {
                            t.rotation = {0, 0, 0};
                            t.angle = 0;
                        }
                        group.triangles.push_back(t);
                    }
                }
                _groups.push_back(group);
            }
        }

        if (!cfg.exists("lights")) {
            throw std::runtime_error("Lights section missing");
        }
        Setting& lightConfig = cfg.lookup("lights");
        lightConfig.lookupValue("ambient", _light.ambient);
        lightConfig.lookupValue("diffuse", _light.diffuse);
        if (lightConfig.exists("point")) {
            Setting& pointConfig = lightConfig["point"];
            for (int i = 0; i < pointConfig.getLength(); i++)
                _light.point.push_back(parseVector(pointConfig[i]));
        }
        // if (lightConfig.exists("directional")) {
        //     Setting& dirConfig = lightConfig["directional"];
        //     if (dirConfig.getLength() == 0) {
        //         _light.directional.push_back({0, 0, 0});
        //     } else {
        //         for (int i = 0; i < dirConfig.getLength(); ++i)
        //             _light.directional.push_back(parseVector(dirConfig[i]));
        //     }
        // }
        // if (lightConfig.exists("color")) {
        //     _light.color = parseColor(lightConfig["color"]);
        // } else {
        //     _light.color = {255, 255, 255};
        // }
        if (lightConfig.exists("directional")) {
            Setting& dirConfig = lightConfig["directional"];
            for (int i = 0; i < dirConfig.getLength(); i++) {
                Directional dl;
                if (dirConfig[i].exists("direction")) {
                    dl.direction = parseVector(dirConfig[i]["direction"]);
                } else {
                    dl.direction = {0, 0, 0};
                }
                if (dirConfig[i].exists("color")) {
                    dl.color = parseColor(dirConfig[i]["color"]);
                } else {
                    dl.color = {255, 255, 255};
                }
                _light.directional.push_back(dl);
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return false;
    }

    return true;
}
 
/**
 * @brief Récupère la caméra définie dans la scène.
 * @return Référence constante sur l'objet `CAMERA`.
 */
const CAMERA& Parsing::getCamera() const
{ 
    return _camera;
}

/**
 * @brief Récupère la liste des sphères présentes dans la scène.
 * @return Référence constante sur le vecteur de sphères.
 */
const std::vector<SPHERE>& Parsing::getSpheres() const
{
    return _spheres;
}

/**
 * @brief Récupère la liste des plans présents dans la scène.
 * @return Référence constante sur le vecteur de plans.
 */
const std::vector<PLANE>& Parsing::getPlanes() const
{
    return _planes;
}

/**
 * @brief Récupère la liste des cylindres présents dans la scène.
 * @return Référence constante sur le vecteur de cylindres.
 */

const std::vector<CYLINDER>& Parsing::getCylinders() const
{
    return _cylinders;
}

/**
 * @brief Récupère la liste des cônes présents dans la scène.
 * @return Référence constante sur le vecteur de cônes.
 */
const std::vector<CONE>& Parsing::getCones() const
{
    return _cones;
}

/**
 * @brief Récupère la configuration de l'éclairage dans la scène.
 * @return Référence constante sur l'objet `LIGHT`.
 */
const LIGHT& Parsing::getLight() const
{
    return _light;
}

/**
 * @brief Récupère la liste des triangles présents dans la scène.
 * @return Référence constante sur le vecteur de triangles.
 */
const std::vector<TRIANGLE>& Parsing::getTriangles() const
{
    return _triangles;
}

/**
 * @brief Récupère la liste des groupes d'objets présents dans la scène.
 * @return Référence constante sur le vecteur de groupes.
 */
const std::vector<GROUP>& Parsing::getGroups() const
{
    return _groups;
}