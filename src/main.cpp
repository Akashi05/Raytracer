/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** main.cpp
*/

#include <fstream>
#include "../include/Scene.hpp"
#include "../include/SceneFactory.hpp"
#include "../include/parsing.hpp"
#include "../include/AmbientLight.hpp"
#include <SFML/Graphics.h>

std::vector<Math::Vector3D> renderScene(const Scene& scene, const std::string& filename)
{
    const RayTracer::Camera& cam = scene.cam;
    int width = cam.getWidth();
    int height = cam.getHeight();
    std::vector<Math::Vector3D> pixels(width * height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            RayTracer::Ray ray = cam.generateRay(x, y);
            Math::Point3D intersection_point;
            Math::Vector3D normal;
            Math::Vector3D color;

            if (scene.intersection(ray, intersection_point, normal, color)) {
                Math::Vector3D pixel_color = color;
                for (const auto& light : scene.lights) {
                    pixel_color = light->compute(intersection_point, normal, pixel_color, scene);
                }
                pixels[y * width + x] = pixel_color;
            } else {
                pixels[y * width + x] = Math::Vector3D(0, 0, 0);
            }
        }
    }

    std::ofstream out_file(filename, std::ios::out);
    out_file << "P3\n" << width << " " << height << "\n255\n";
    for (const auto& pixel : pixels) {
        int r = std::min(255, std::max(0, static_cast<int>(pixel.x)));
        int g = std::min(255, std::max(0, static_cast<int>(pixel.y)));
        int b = std::min(255, std::max(0, static_cast<int>(pixel.z)));
        out_file << r << " " << g << " " << b << " ";
    }
    out_file.close();
    return pixels;
}


void displaySFML(const std::vector<Math::Vector3D>& pixels, int width, int height, sf::RenderWindow& window)
{
    sf::Image image;
    image.create(width, height);
    sf::Texture texture;
    sf::Sprite sprite;

    for (unsigned int y = 0; y < height; y++) {
        for (unsigned int x = 0; x < width; x++) {
            const Math::Vector3D& color = pixels[y * width + x];
            sf::Uint8 red = static_cast<sf::Uint8>(color.getX());
            sf::Uint8 green = static_cast<sf::Uint8>(color.getY());
            sf::Uint8 blue = static_cast<sf::Uint8>(color.getZ());
            image.setPixel(x, y, sf::Color(red, green, blue));
        }
    }
    texture.loadFromImage(image);
    sprite.setTexture(texture);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }
        window.clear();
        window.draw(sprite);
        window.display();
    }
}

/**
 * @brief Point d'entrée du programme de ray tracing.
 * @param ac Nombre d'arguments.
 * @param av Liste des arguments (`config_file` attendu).
 * @return Code de sortie (`84` en cas d'erreur, `0` si succès).
 */
int main(int ac, char **av) 
{
    if (ac != 2) {
        std::cerr << "Usage: ./raytracer <config_file>" << std::endl;
        return 84;
    }

    Parsing parser(av[1]);
    if (!parser.parseConfig()) {
        std::cerr << "Incorrect format" << std::endl;
        return 84;
    }
    std::vector<Math::Vector3D> pixels;
    Scene scene = SceneFactory::createScene(parser);
    sf::RenderWindow window(sf::VideoMode(scene.cam.getWidth(), scene.cam.getHeight()), "RAYTRACER");
    pixels = renderScene(scene, "out.ppm");
    displaySFML(pixels, scene.cam.getWidth(), scene.cam.getHeight(), window);
    return 0;
}
