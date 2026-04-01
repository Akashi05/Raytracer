/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-raytracer-romaric.dega
** File description:
** SceneFactory.cpp
*/

#include "../../include/SceneFactory.hpp"

void SceneFactory::setCamera(Scene& scene, const CAMERA& camera)
{
    scene.cam = RayTracer::Camera(
        Math::Point3D(camera.position.x, camera.position.y, camera.position.z),
        Math::Vector3D(0, 0, -1),
        camera.fov,
        camera.resol.width,
        camera.resol.height
    );
}

void SceneFactory::addSphere(Scene &scene, const SPHERE& sphere)
{
    std::vector<std::unique_ptr<ITransform>> transforms;
    transforms.push_back(std::make_unique<Translation>(
        Math::Vector3D(sphere.translation.x, sphere.translation.y, sphere.translation.z)
    ));
    transforms.push_back(std::make_unique<Rotation>(
        Math::Vector3D(sphere.rotation.x, sphere.rotation.y, sphere.rotation.z), sphere.angle
    ));
    std::unique_ptr<IPrimitive> new_sphere = std::make_unique<Sphere>(
        Math::Point3D(sphere.position.x, sphere.position.y, sphere.position.z),
        static_cast<double>(sphere.radius),
        Math::Vector3D(sphere.color.r, sphere.color.g, sphere.color.b),
        Math::Vector3D(0, 0, 0),
        transforms
    );
    scene.add_primitive(std::move(new_sphere));
}

void SceneFactory::addPlane(Scene &scene, const PLANE& plane)
{
    std::vector<std::unique_ptr<ITransform>> transforms;
    transforms.push_back(std::make_unique<Translation>(
        Math::Vector3D(plane.translation.x, plane.translation.y, plane.translation.z)
    ));
    transforms.push_back(std::make_unique<Rotation>(
        Math::Vector3D(plane.rotation.x, plane.rotation.y, plane.rotation.z), plane.angle
    ));
    std::unique_ptr<IPrimitive> new_plane = std::make_unique<Plane>(
        Math::Point3D(plane.position.x, plane.position.y, plane.position.z),
        Math::Vector3D(plane.normal.x, plane.normal.y, plane.normal.z),
        Math::Vector3D(plane.color.r, plane.color.g, plane.color.b),
        transforms
    );
    scene.add_primitive(std::move(new_plane));
}

void SceneFactory::addCylinder(Scene &scene, const CYLINDER& cylinder)
{
    std::vector<std::unique_ptr<ITransform>> transforms;
    transforms.push_back(std::make_unique<Translation>(
        Math::Vector3D(cylinder.translation.x, cylinder.translation.y, cylinder.translation.z)
    ));
    transforms.push_back(std::make_unique<Rotation>(
        Math::Vector3D(cylinder.rotation.x, cylinder.rotation.y, cylinder.rotation.z), cylinder.angle
    ));
    std::unique_ptr<IPrimitive> new_cylinder = std::make_unique<Cylinder>(
        Math::Point3D(cylinder.base.x, cylinder.base.y, cylinder.base.z),
        static_cast<double>(cylinder.radius),
        static_cast<double>(cylinder.height),
        Math::Vector3D(cylinder.color.r, cylinder.color.g, cylinder.color.b),
        transforms
    );
    scene.add_primitive(std::move(new_cylinder));
}

void SceneFactory::addCone(Scene& scene, const CONE& cone)
{
    std::vector<std::unique_ptr<ITransform>> transforms;
    transforms.push_back(std::make_unique<Translation>(
        Math::Vector3D(cone.translation.x, cone.translation.y, cone.translation.z)
    ));
    transforms.push_back(std::make_unique<Rotation>(
        Math::Vector3D(cone.rotation.x, cone.rotation.y, cone.rotation.z), cone.angle
    ));
    std::unique_ptr<IPrimitive> new_cone = std::make_unique<Cone>(
        Math::Point3D(cone.apex.x, cone.apex.y, cone.apex.z),
        Math::Vector3D(cone.axis.x, cone.axis.y, cone.axis.z),
        static_cast<double>(cone.angle),
        static_cast<double>(cone.height),
        Math::Vector3D(cone.color.r, cone.color.g, cone.color.b),
        transforms
    );
    scene.add_primitive(std::move(new_cone));
}

void SceneFactory::addTriangle(Scene& scene, const TRIANGLE& triangle)
{
    std::vector<std::unique_ptr<ITransform>> transforms;
    transforms.push_back(std::make_unique<Translation>(
        Math::Vector3D(triangle.translation.x, triangle.translation.y, triangle.translation.z)
    ));
    transforms.push_back(std::make_unique<Rotation>(
        Math::Vector3D(triangle.rotation.x, triangle.rotation.y, triangle.rotation.z), triangle.angle
    ));
    std::unique_ptr<IPrimitive> new_triangle = std::make_unique<Triangle>(
        Math::Point3D(triangle.sommet1.x, triangle.sommet1.y, triangle.sommet1.z),
        Math::Point3D(triangle.sommet2.x, triangle.sommet2.y, triangle.sommet2.z),
        Math::Point3D(triangle.sommet3.x, triangle.sommet3.y, triangle.sommet3.z),
        Math::Vector3D(triangle.color.r, triangle.color.g, triangle.color.b),
        transforms
    );
    scene.add_primitive(std::move(new_triangle));
}

void SceneFactory::addLights(Scene& scene, const LIGHT& light)
{
    std::unique_ptr<ILight> ambiant_light = std::make_unique<AmbientLight>(
        light.ambient
    );
    scene.add_light(std::move(ambiant_light));
    for (const auto &dir : light.directional) {
        std::unique_ptr<DirectionalLight> new_dir_light = std::make_unique<DirectionalLight>(
            Math::Vector3D(dir.direction.x, dir.direction.y, dir.direction.z),
            light.diffuse,
            Math::Vector3D(dir.color.r, dir.color.g, dir.color.b)
        );
        scene.add_light(std::move(new_dir_light));
    }
    // for (const auto &pos : light.point) {
    //     std::unique_ptr<PointLight> new_point_light = std::make_unique<PointLight>(
    //         Math::Point3D(pos.x, pos.y, pos.z),
    //         light.diffuse
    //     );
    //     scene.add_light(std::move(new_point_light));
    // }
}

void SceneFactory::addGroups(Scene& scene, const GROUP& group)
{
    auto composite = std::make_unique<Composite>();
    for (const auto& sphere : group.spheres) {
        std::vector<std::unique_ptr<ITransform>> transforms;
        transforms.push_back(std::make_unique<Translation>(
            Math::Vector3D(sphere.translation.x, sphere.translation.y, sphere.translation.z)
        ));
        transforms.push_back(std::make_unique<Rotation>(
            Math::Vector3D(sphere.rotation.x, sphere.rotation.y, sphere.rotation.z), sphere.angle));
        composite->add(std::make_unique<Sphere>(
            Math::Point3D(sphere.position.x, sphere.position.y, sphere.position.z),
            static_cast<double>(sphere.radius),
            Math::Vector3D(sphere.color.r, sphere.color.g, sphere.color.b),
            Math::Vector3D(0, 0, 0),
            transforms
        ));
    }
    for (const auto& plane : group.planes) {
        std::vector<std::unique_ptr<ITransform>> transforms;
        transforms.push_back(std::make_unique<Translation>(
            Math::Vector3D(plane.translation.x, plane.translation.y, plane.translation.z)));
        transforms.push_back(std::make_unique<Rotation>(
            Math::Vector3D(plane.rotation.x, plane.rotation.y,plane.rotation.z), plane.angle));
        composite->add(std::make_unique<Plane>(
            Math::Point3D(plane.position.x, plane.position.y, plane.position.z),
            Math::Vector3D(plane.normal.x, plane.normal.y, plane.normal.z),
            Math::Vector3D(plane.color.r, plane.color.g, plane.color.b),
            transforms
        ));
    }
    for (const auto& cylinder : group.cylinders) {
        std::vector<std::unique_ptr<ITransform>> transforms;
        transforms.push_back(std::make_unique<Translation>(
            Math::Vector3D(cylinder.translation.x, cylinder.translation.y, cylinder.translation.z)));
        transforms.push_back(std::make_unique<Rotation>(
            Math::Vector3D(cylinder.rotation.x, cylinder.rotation.y, cylinder.rotation.z), cylinder.angle));
        composite->add(std::make_unique<Cylinder>(
            Math::Point3D(cylinder.base.x, cylinder.base.y, cylinder.base.z),
            cylinder.radius,
            cylinder.height,
            Math::Vector3D(cylinder.color.r, cylinder.color.g, cylinder.color.b),
            transforms
        ));
    }
    for (const auto& cone : group.cones) {
        std::vector<std::unique_ptr<ITransform>> transforms;
        transforms.push_back(std::make_unique<Translation>(
            Math::Vector3D(cone.translation.x, cone.translation.y, cone.translation.z)));
        transforms.push_back(std::make_unique<Rotation>(
            Math::Vector3D(cone.rotation.x, cone.rotation.y, cone.rotation.z), cone.angle));
        composite->add(std::make_unique<Cone>(
            Math::Point3D(cone.apex.x, cone.apex.y, cone.apex.z),
            Math::Vector3D(cone.axis.x, cone.axis.y, cone.axis.z),
            cone.angle,
            cone.height,
            Math::Vector3D(cone.color.r, cone.color.g, cone.color.b),
            transforms
        ));
    }
    for (const auto& triangle : group.triangles) {
        std::vector<std::unique_ptr<ITransform>> transforms;
        transforms.push_back(std::make_unique<Translation>(
            Math::Vector3D(triangle.translation.x, triangle.translation.y, triangle.translation.z)));
        transforms.push_back(std::make_unique<Rotation>(
            Math::Vector3D(triangle.rotation.x, triangle.rotation.y, triangle.rotation.z), triangle.angle));

        composite->add(std::make_unique<Triangle>(
            Math::Point3D(triangle.base.x, triangle.base.y, triangle.base.z),
            Math::Point3D(triangle.sommet1.x, triangle.sommet1.y, triangle.sommet1.z),
            Math::Point3D(triangle.sommet2.x, triangle.sommet2.y, triangle.sommet2.z),
            Math::Vector3D(triangle.color.r, triangle.color.g, triangle.color.b),
            transforms
        ));
    }
    scene.add_primitive(std::move(composite));
}

Scene SceneFactory::createScene(const Parsing& parser)
{
    Scene scene;
    setCamera(scene, parser.getCamera());
    
    for (const auto& sphere : parser.getSpheres()) {
        addSphere(scene, sphere);
    }
    for (const auto& plane : parser.getPlanes()) {
        addPlane(scene, plane);
    }
    for (const auto& cylinder : parser.getCylinders()) {
        addCylinder(scene, cylinder);
    }
    for (const auto& cone : parser.getCones()) {
        addCone(scene, cone);
    }
    for (const auto& triangle : parser.getTriangles()) {
        addTriangle(scene, triangle);
    }
    for (const auto& group : parser.getGroups()) {
        addGroups(scene, group);
    }
    addLights(scene, parser.getLight());
    return scene;
}