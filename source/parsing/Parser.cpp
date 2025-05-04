/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Parser
*/

// Headers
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
            .addOrigin(camera.get("position").asPoint3D())
            .addRotation(camera.get("rotation").asVector3D())
            .addResolution(camera.get("resolution").asPoint2D("width", "height"))
            .build();
}

std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::IPrimitives>>> RayTracer::Parsing::Parser::createObjects(void)
{
    Object objectsConfig = this->_root.get("primitives");
    std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::IPrimitives>>> objects;

    for (int i = 0; i < objectsConfig.length(); i++) {
        Object object = objectsConfig.get()[i];
        std::string type = object.get("type");
        RayTracer::PluginsLoader loader("./plugins/" + type + ".so");
        std::shared_ptr<IPrimitives> primitive = loader.getInstance<RayTracer::IPrimitives>("createPrimitive");

        for (auto &[key, val] : object.asGroup()) {
            if (key == "material" || key == "type")
                continue;
            if (!primitive->setAttribute(key, val))
                throw RayTracer::Errors::PluginError("Can't set: " + key);
        }
        objects.push_back(std::make_tuple(std::make_shared<RayTracer::PluginsLoader>(loader), primitive));
    }
    return objects;
}

std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> RayTracer::Parsing::Parser::createLights(void)
{
    Object lightsConfig = this->_root.get("lights");
    std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> lights;

    for (int i = 0; i < lightsConfig.length(); i++) {
        Object light = lightsConfig.get()[i];
        std::string type = light.get("type");
        RayTracer::PluginsLoader loader("./plugins/" + type + ".so");
        std::shared_ptr<ILights> lightObj = loader.getInstance<RayTracer::ILights>("createLight");

        for (auto &[key, val] : light.asGroup()) {
            if (key == "type" || key == "intensity")
                continue;
            if (!lightObj->setAttribute(key, val))
                throw RayTracer::Errors::PluginError("Can't set: " + key);
        }
        lights.push_back(std::make_tuple(std::make_shared<RayTracer::PluginsLoader>(loader), lightObj));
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
