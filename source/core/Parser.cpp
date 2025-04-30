/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Parser
*/

#include "Parser.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"

// Constructors
RayTracer::Parser::Parser(const std::string &filepath)
{
    try {
        this->_cfg.readFile(filepath.c_str());
    } catch (const std::exception &e) {
        throw Errors("Error on: " + filepath);
    }
}

// Destructors
RayTracer::Parser::~Parser()
{
    this->_cfg.clear();
}

// Methods
std::shared_ptr<RayTracer::Camera> RayTracer::Parser::createCamera(void)
{
    const libconfig::Setting &camera = this->_cfg.lookup("camera");
    const libconfig::Setting &resolution = camera.lookup("resolution");
    const libconfig::Setting &position = camera.lookup("position");
    const libconfig::Setting &rotation = camera.lookup("rotation");

    int width = resolution.lookup("width");
    int height = resolution.lookup("height");

    double x = position.lookup("x");
    double y = position.lookup("y");
    double z = position.lookup("z");

    double rx = rotation.lookup("x");
    double ry = rotation.lookup("y");
    double rz = rotation.lookup("z");

    double fov = camera.lookup("fov");

    return RayTracer::CameraBuilder()
            .addFOV(fov)
            .addOrigin(Math::Point3D(x, y, z))
            .addRotation(Math::Vector3D(rx, ry, rz))
            .addResolution(Math::Point2D(width, height))
            .build();
}

std::vector<std::shared_ptr<RayTracer::IObjects>> RayTracer::Parser::createObjects(void)
{
    const libconfig::Setting &objectsConfig = this->_cfg.lookup("objects");
    std::vector<std::shared_ptr<RayTracer::IObjects>> objects;

    for (int i = 0; i < objectsConfig.getLength(); i++) {
        const libconfig::Setting &object = objectsConfig[i];
        std::string type = object.lookup("type");

        if (type == "sphere") {
            const libconfig::Setting &color = object.lookup("color");
            int r = color.lookup("r");
            int g = color.lookup("g");
            int b = color.lookup("b");

            double radius = object.lookup("r");

            int x = object.lookup("x");
            int y = object.lookup("y");
            int z = object.lookup("z");

            objects.push_back(RayTracer::SphereBuilder().addColor(Color(r, g, b)).addCenter(RayTracer::Math::Point3D(x, y, z)).addRadius(radius).build());
        }
        if (type == "plane") {
            const libconfig::Setting &color = object.lookup("color");
            int r = color.lookup("r");
            int g = color.lookup("g");
            int b = color.lookup("b");

            RayTracer::Math::Axis axis = RayTracer::Math::Axis::NONE;
            if (strcmp(object.lookup("axis"), "Z") == 0) {
                axis = RayTracer::Math::Axis::Z;
            } else if (strcmp(object.lookup("axis"), "X") == 0)
                axis = RayTracer::Math::Axis::X;
            else if (strcmp(object.lookup("axis"), "Y") == 0)
                axis = RayTracer::Math::Axis::Y;

            double position = object.lookup("position");
            int x = object.lookup("x");
            int y = object.lookup("y");
            int z = object.lookup("z");

            objects.push_back(RayTracer::PlaneBuilder().addColor(Color(r, g, b)).addAxis(axis).addAngle(RayTracer::Math::Point3D(x, y, z)).addPostion(position).build());

        }
    }
    return objects;
}

std::vector<std::shared_ptr<RayTracer::ILights>> RayTracer::Parser::createLights(void)
{
    const libconfig::Setting &lightsConfig = this->_cfg.lookup("lights").lookup("instances");
    std::vector<std::shared_ptr<RayTracer::ILights>> lights;

    for (int i = 0; i < lightsConfig.getLength(); i++) {
        const libconfig::Setting &light = lightsConfig[i];
        std::string type = light.lookup("type");

        if (type == "directional") {
            int x = light.lookup("x");
            int y = light.lookup("y");
            int z = light.lookup("z");

            lights.push_back(std::make_shared<RayTracer::Directional>(Math::Point3D(x, y, z), Color(255, 255, 255)));
        }
    }
    return lights;
}

std::shared_ptr<RayTracer::Scene> RayTracer::Parser::createScene(void)
{
    const libconfig::Setting &lightsConfig = this->_cfg.lookup("lights");

    return RayTracer::SceneBuilder()
            .addCamera(this->createCamera())
            .addLights(this->createLights())
            .addAmbient(lightsConfig.lookup("ambient"))
            .addDiffuse(lightsConfig.lookup("diffuse"))
            .addObjects(this->createObjects())
            .build();
}
