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

std::vector<RayTracer::Primitive> RayTracer::Parsing::Parser::createPrimitives(void)
{
    Object primitivesConfig = this->_root.get("primitives");
    std::vector<Primitive> primitives;

    for (int i = 0; i < primitivesConfig.length(); i++) {
        Object primitive = primitivesConfig.get()[i];
        std::string type = primitive.get("type");
        RayTracer::PluginsManager loader("./plugins/" + type + ".so");
        std::shared_ptr<IPrimitives> primitiveObj = loader.getInstance<RayTracer::IPrimitives>("createPrimitive");

        for (auto &[key, val] : primitive.asGroup()) {
            if (key == "type")
                continue;
            if (!primitiveObj->setAttribute(key, val))
                throw RayTracer::Errors::PluginError("Can't set: " + key);
        }
        primitiveObj->display();
        primitives.push_back(Primitive(std::make_shared<RayTracer::PluginsManager>(loader), primitiveObj));
    }
    return primitives;
}

std::vector<RayTracer::Light> RayTracer::Parsing::Parser::createLights(void)
{
    Object lightsConfig = this->_root.get("lights");
    std::vector<Light> lights;

    for (int i = 0; i < lightsConfig.length(); i++) {
        Object light = lightsConfig.get()[i];
        std::string type = light.get("type");
        RayTracer::PluginsManager loader("./plugins/" + type + ".so");
        std::shared_ptr<ILights> lightObj = loader.getInstance<RayTracer::ILights>("createLight");

        for (auto &[key, val] : light.asGroup()) {
            if (key == "type" || key == "intensity")
                continue;
            if (!lightObj->setAttribute(key, val))
                throw RayTracer::Errors::PluginError("Can't set: " + key);
        }
        lightObj->display();
        lights.push_back(Light(std::make_shared<RayTracer::PluginsManager>(loader), lightObj));
    }
    return lights;
}

std::map<std::string, RayTracer::Material> RayTracer::Parsing::Parser::createMaterials(void)
{
    Object materialConfig = this->_root.get("materials");
    std::map<std::string, Material> materials;

    for (int i = 0; i < materialConfig.length(); i++) {
        Object material = materialConfig.get()[i];
        std::string type = material.get("type");
        RayTracer::PluginsManager loader("./plugins/" + type + ".so");
        std::shared_ptr<IMaterials> materialObj = loader.getInstance<RayTracer::IMaterials>("createMaterial");

        for (auto &[key, val] : material.asGroup()) {
            if (key == "type" || key == "name" || key == "fuzz" || key == "reflectivity")
                continue;
            if (!materialObj->setAttribute(key, val))
                throw RayTracer::Errors::PluginError("Can't set: " + key);
        }
        materialObj->display();
        materials.emplace(material.get("name"), Material(std::make_shared<RayTracer::PluginsManager>(loader), materialObj));
    }
    return materials;
}

std::shared_ptr<RayTracer::Scene> RayTracer::Parsing::Parser::createScene(void)
{
    Object sceneConfig = this->_root.get("scene");

    return RayTracer::SceneBuilder()
            .addCamera(this->createCamera())
            .addLights(this->createLights())
            .addMaterials(this->createMaterials())
            .addAmbient(sceneConfig.get("ambient"))
            .addDiffuse(sceneConfig.get("diffuse"))
            .addPrimitives(this->createPrimitives())
            .build();
}
