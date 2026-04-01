#ifndef PARSING_HPP
#define PARSING_HPP

#include <libconfig.h++>
#include <cmath>
#include <iostream> 
#include <vector>
#include <string>
#include <fstream>
#include <sstream>

/**
 * @struct Vector3
 * @brief Représente un vecteur 3D avec des coordonnées x, y et z.
 */
struct Vector3 {
    int x; /**< Coordonnée X */
    int y; /**< Coordonnée Y */
    int z; /**< Coordonnée Z */
};

/**
 * @struct Color
 * @brief Définit une couleur en format RGB.
 */
struct Color {
    int r; /**< Rouge */
    int g; /**< Vert */
    int b; /**< Bleu */
};

/**
 * @struct Resol
 * @brief Contient la résolution de l'image.
 */
struct Resol {
    int width; /**< Largeur de l'image */
    int height; /**< Hauteur de l'image */
};

/**
 * @struct CAMERA
 * @brief Définit la caméra utilisée dans la scène.
 */
struct CAMERA {
    Resol resol; /**< Résolution de l'image */
    Vector3 position; /**< Position de la caméra */
    Vector3 rotation; /**< Rotation de la caméra */
    double angle; /**< Angle de rotation */
    float fov;  /**< Champ de vision */
    Vector3 translation; /**< Déplacement de la caméra */
};

/**
 * @struct SPHERE
 * @brief Représente une sphère dans la scène.
 */
struct SPHERE {
    Vector3 position; /**< Position de la sphère */
    int radius; /**< Rayon de la sphère */
    Color color; /**< Couleur de la sphère */
    Vector3 translation; /**< Déplacement */
    Vector3 rotation; /**< Rotation */
    float angle; /**< Angle de rotation */
};

/**
 * @struct PLANE
 * @brief Définit un plan dans la scène.
 */
struct PLANE {
    Vector3 position; /**< Position du plan */
    Vector3 normal; /**< Normale du plan */
    Color color; /**< Couleur du plan */
    double angle; /**< Angle du plan */
    Vector3 translation; /**< Déplacement */
    Vector3 rotation; /**< Rotation */
};

/**
 * @struct CYLINDER
 * @brief Définit un cylinde dans la scène.
 */
struct CYLINDER {
    Vector3 base; /**< Position de la base du cylinde */
    Vector3 axis; /**< Position de la axis du cylinde */
    double radius; /**< Rayon du cylinde */
    int height;  /**< Hauter du cylinde */
    Color color; /**< Couleur du cylinde */
    Vector3 translation;  /**< Déplacement */
    Vector3 rotation; /**< Rotation */
    double angle; /**< Angle de rotation */
};

struct CONE {
    Vector3 apex; /**< Position de la apex du cone */
    Vector3 axis; /**< Position de la axis du cone */
    double angle; /**< Angle du cone*/
    Color color; /**< Couleur du cone */
    int height; /**< Hauteur du cone*/
    Vector3 translation; /**< Déplacement */
    Vector3 rotation; /**< Rotation */
    double angles; /**< Angle de rotation */
};

struct TRIANGLE {
    Vector3 base; /**< Position de la base du triangle */
    Vector3 org; /**< Position de la origine du triangle */
    Vector3 sommet1; /**< Position de la sommet1 du triangle */
    Vector3 sommet2; /**< Position de la sommet2 du triangle */
    Vector3 sommet3; /**< Position de la sommet3 du triangle */
    Color color; /**< Couleur du triangle */
    Vector3 translation; /**< Déplacement */
    Vector3 rotation; /**< Rotation */
    double angle; /**< Angle de rotation */
};

/**
 * @struct GROUP
 * @brief regroupe des primitives.
 */
struct GROUP {
    std::vector<SPHERE> spheres;
    std::vector<CONE> cones;
    std::vector<PLANE> planes;
    std::vector<CYLINDER> cylinders;
    std::vector<TRIANGLE> triangles;
    Vector3 translation;
    Vector3 rotation;
    float angle;
};

struct Directional {
    Vector3 direction;
    Color color;
};


/**
 * @struct LIGHT
 * @brief Contient la configuration de l'éclairage dans la scène.
 */
struct LIGHT {
    double ambient; /**< Intensité de la lumière ambiante (valeur entre 0 et 1) */
    double diffuse; /**< Intensité de la lumière diffuse (valeur entre 0 et 1) */
    std::vector<Vector3> point;  /**< Liste des sources de lumière ponctuelles */
    std::vector<Directional> directional; /**< Liste des sources de lumière directionnelles */
};

/**
 * @class Parsing
 * @brief Classe qui gère la lecture du fichier de configuration et l'extraction des objets de la scène.
 */
class Parsing {
private:
    libconfig::Config cfg; /**< Objet de configuration libconfig++ */
    std::string filename; /**< Nom du fichier de configuration */
    CAMERA _camera; /**< Caméra de la scène */
    std::vector<SPHERE> _spheres; /**< Liste des sphères */
    std::vector<PLANE> _planes; /**< Liste des plans */
    std::vector<CYLINDER> _cylinders; /**< Liste des cylindres */
    std::vector<CONE> _cones; /**< Liste des cônes */
    std::vector<TRIANGLE> _triangles; /**< Liste des triangles */
    std::vector<GROUP> _groups; /**< Groupes d'objets */
    LIGHT _light; /**< Configuration de l'éclairage */

    Vector3 parseVector(const libconfig::Setting& setting) const;
    Color parseColor(const libconfig::Setting& setting) const;
    Resol parseResol(const libconfig::Setting& setting) const;
    
public:
/**
     * @brief Constructeur de Parsing.
     * @param filename Nom du fichier de configuration.
     */
    explicit Parsing(const std::string& filename);
     /**
     * @brief Destructeur de Parsing.
     */
    ~Parsing();
    /**
     * @brief Parse le fichier de configuration et initialise les objets de la scène.
     * @return `true` si le parsing est réussi, sinon `false`.
     */
    bool parseConfig();
    /**
     * @brief Récupère la liste des sphères.
     * @return Référence constante sur le vecteur de sphères.
     */
    const CAMERA& getCamera() const;
    /**
     * @brief Récupère la liste des plans.
     * @return Référence constante sur le vecteur de plans.
     */
    const std::vector<SPHERE>& getSpheres() const;
    /**
     * @brief Récupère la liste des cylindres.
     * @return Référence constante sur le vecteur de cylindres.
     */
    const std::vector<PLANE>& getPlanes() const;
    /**
     * @brief Récupère la liste des cônes.
     * @return Référence constante sur le vecteur de cônes.
     */
    const std::vector<CYLINDER>& getCylinders() const;
    /**
     * @brief Récupère la liste des groupes d'objets.
     * @return Référence constante sur le vecteur de groupes.
     */
    const std::vector<CONE>& getCones() const;
    /**
     * @brief Récupère la liste des groupes d'objets.
     * @return Référence constante sur le vecteur de groupes.
     */
    const std::vector<GROUP>& getGroups() const;
    /**
     * @brief Récupère la liste des triangles.
     * @return Référence constante sur le vecteur de triangles.
     */
    const std::vector<TRIANGLE>& getTriangles() const;
    /**
     * @brief Récupère la configuration de l'éclairage.
     * @return Référence constante sur la lumière.
     */
    const LIGHT& getLight() const;
};

#endif