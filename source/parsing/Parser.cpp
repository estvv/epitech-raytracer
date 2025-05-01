/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Parser
*/

#include "Parser.hpp"

// Constructors
RayTracer::Parsing::Parser::Parser(const std::string &filepath)
{
    try {
        this->_root.load(filepath, "./scenes/");
    } catch (const libconfig::FileIOException &e) {
        throw RayTracer::Errors::FileNotFound(filepath);
    } catch (const libconfig::ParseException &e) {
        throw RayTracer::Errors::ParsingError(std::string(e.getFile()) + " at l." + std::to_string(e.getLine()) + ": " + e.getError() + ".");
    }
}

// Destructors
RayTracer::Parsing::Parser::~Parser()
{
}

// Methods
std::shared_ptr<RayTracer::Camera> RayTracer::Parsing::Parser::createCamera(void)
{
    Object camera = this->_root.get("camera");

    return RayTracer::CameraBuilder()
            .addFOV(camera.get("fov"))
            .addOrigin(camera.get("position").asPoint3D("x", "y", "z"))
            .addRotation(camera.get("rotation").asVector3D("x", "y", "z"))
            .addResolution(camera.get("resolution").asPoint2D("width", "height"))
            .build();
}

std::vector<std::shared_ptr<RayTracer::IPrimitives>> RayTracer::Parsing::Parser::createObjects(void)
{
    Object objectsConfig = this->_root.get("primitives");
    std::vector<std::shared_ptr<RayTracer::IPrimitives>> objects;
    // RayTracer::PluginsLoader loader();

    for (int i = 0; i < objectsConfig.length(); i++) {
        Object object = objectsConfig.get()[i];
        std::string type = object.get("type");

        if (type == "sphere") {
            objects.push_back(RayTracer::SphereBuilder()
                            .addColor(object.get("color").asColor("r", "g", "b"))
                            .addCenter(object.get("position").asPoint3D("x", "y", "z"))
                            .addRadius(object.get("radius"))
                            .build());
        }
    }
    return objects;
}

std::vector<std::shared_ptr<RayTracer::ILights>> RayTracer::Parsing::Parser::createLights(void)
{
    Object lightsConfig = this->_root.get("lights");
    std::vector<std::shared_ptr<RayTracer::ILights>> lights;

    for (int i = 0; i < lightsConfig.length(); i++) {
        Object light = lightsConfig.get()[i];
        std::string type = light.get("type");

        if (type == "directional") {
            lights.push_back(std::make_shared<RayTracer::Directional>(light.get("direction").asPoint3D("x", "y", "z"), light.get("color").asColor("r", "g", "b")));
        }
    }
    return lights;
}

std::shared_ptr<RayTracer::Scene> RayTracer::Parsing::Parser::createScene(void)
{
    Object sceneConfig = this->_root.get("scene");

    return RayTracer::SceneBuilder()
            .addCamera(this->createCamera())
            .addLights(this->createLights())
            .addAmbient(sceneConfig.get("ambient"))
            .addDiffuse(sceneConfig.get("diffuse"))
            .addObjects(this->createObjects())
            .build();
}
