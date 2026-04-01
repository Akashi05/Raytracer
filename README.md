RAYTRACER

#BUT:
    Le projet Raytracer consiste à développer un programme en C++ capable de générer une image réaliste en utilisant la technique du ray tracing. Cette technique simule la trajectoire inverse de la lumière pour calculer les interactions entre les objets, les surfaces et les sources lumineuses dans une scène.

#Objectifs:
    1️- Lecture du fichier de scène (scene.cfg) pour récupérer la configuration des objets.
    2️- Calcul des intersections des rayons lumineux avec les objets présents dans la scène.
    3️- Détermination des couleurs en fonction des matériaux et de la lumière.
    4️- Affichage et exportation de l’image générée.

lien utilise pour faire le parsing: https://hyperrealm.github.io/libconfig/libconfig_manual.html

Vector3D / Point3D / Matrix

    Gèrent les opérations vectorielles (produit scalaire, normalisation, croisement).
    La classe Matrix permet les transformations linéaires et les rotations.

Translation / Rotation

    Translation applique un déplacement à un rayon.
    Rotation modifie l’orientation d’un rayon en appliquant une matrice de rotation.

Primitives géométriques

    Sphere

    Vérifie l’intersection avec un rayon à l’aide de l’équation quadratique.
    Calcule la normale du point d’intersection.

    Cylinder

    Résout l’équation du cylindre (x² + z² = r²).
    Filtre les intersections hors de la hauteur définie.
    Calcule une normale perpendiculaire à la surface.

    Cone

    Applique les transformations sur le rayon avant de tester l’intersection.
    Vérifie si l’intersection est dans les limites du cône (hauteur).
    Retourne une normale calculée selon l’inclinaison du cône.

    Plane

    Vérifie si un rayon coupe un plan infini en utilisant le produit scalaire.
    Ignore les intersections derrière la caméra.

    Triangle

    Implémente l’algorithme de Möller-Trumbore pour tester l’intersection.
    Vérifie que le point est dans le triangle en calculant u et v.
    Détermine la normale par produit vectoriel des arêtes.

    Composite

    Permet d’organiser plusieurs primitives comme un seul objet.
    Détecte la collision la plus proche.

    AmbientLight

    Fournit un éclairage uniforme (sans direction).
    Multiplie la couleur par un facteur de luminosité.

    DirectionalLight

    Simule une lumière directionnelle (comme le soleil).
    Vérifie si un point est dans l’ombre en envoyant un rayon d’ombre.
    Applique la lumière diffuse selon l’orientation de l’objet.

    Scene::inShadow()

    Vérifie si un point est bloqué par un objet devant la lumière.

    Scene::intersection()

    Détecte l’objet le plus proche touché par un rayon.
    Retourne la couleur et la normale du point visible.

Gestion de la scène et rendu
   SceneFactory

    Utilise le design pattern Factory pour générer une scène complète.
    Ajoute les primitives et lumières selon la configuration du parsing.

   Scene

    Contient les objets, lumières et caméra de la scène.
    Vérifie les intersections et les ombres.

   renderScene()

    Génère l’image en traversant chaque pixel et calculant l’éclairage.
    Écrit l’image dans un fichier PPM (out.ppm).

   main()

    Charge une scène depuis un fichier de configuration.
    Lance le rendu de l’image en appelant renderScene().

