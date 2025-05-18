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

    return CameraBuilder()
            .addFOV(camera.get("fov"))
            .addOrigin(camera.get("position").asPoint3D())
            .addRotation(camera.get("rotation").asVector3D())
            .addResolution(camera.get("resolution").asPoint2D("width", "height"))
            .build();
}

std::vector<std::shared_ptr<RayTracer::Primitive>> RayTracer::Parsing::Parser::createPrimitives(void)
{
    Object primitivesConfig = this->_root.get("primitives");
    std::vector<std::shared_ptr<Primitive>> primitives;

    for (int i = 0; i < primitivesConfig.length(); i++) {
        Object primitive = primitivesConfig.get()[i];
        std::string type = primitive.get("type");
        RayTracer::PluginsManager loader("./plugins/" + type + ".so");
        std::shared_ptr<IPrimitives> primitiveObj = loader.getInstance<RayTracer::IPrimitives>("createPrimitive");

        for (auto &[key, val] : primitive.asGroup()) {
            if (key == "type")
                continue;
            if (!primitiveObj->setAttribute(key, val))
                throw RayTracer::Errors::PluginError("Can't set primitives: " + key);
        }
        primitiveObj->display();
        primitives.push_back(std::make_shared<Primitive>(std::make_shared<RayTracer::PluginsManager>(loader), primitiveObj));
    }
    return primitives;
}

std::vector<std::shared_ptr<RayTracer::Light>> RayTracer::Parsing::Parser::createLights(void)
{
    Object lightsConfig = this->_root.get("lights");
    std::vector<std::shared_ptr<Light>> lights;

    for (int i = 0; i < lightsConfig.length(); i++) {
        Object light = lightsConfig.get()[i];
        std::string type = light.get("type");
        RayTracer::PluginsManager loader("./plugins/" + type + ".so");
        std::shared_ptr<ILights> lightObj = loader.getInstance<RayTracer::ILights>("createLight");

        for (auto &[key, val] : light.asGroup()) {
            if (key == "type" || key == "intensity")
                continue;
            if (!lightObj->setAttribute(key, val))
                throw RayTracer::Errors::PluginError("Can't set light: " + key);
        }
        lightObj->display();
        lights.push_back(std::make_shared<Light>(std::make_shared<RayTracer::PluginsManager>(loader), lightObj));
    }
    return lights;
}

std::vector<std::shared_ptr<RayTracer::Models::Model>> RayTracer::Parsing::Parser::createModels(Object modelsConfig)
{
    Object modelConfig = modelsConfig.get("models");
    std::vector<std::shared_ptr<Models::Model>> models;

    for (int i = 0; i < modelConfig.length(); i++) {
        Object light = modelConfig.get()[i];
        std::string name = light.get("name");
        RayTracer::PluginsManager loader("./plugins/" + name + ".so");
        std::shared_ptr<Models::IModels> modelObj = loader.getInstance<RayTracer::Models::IModels>("createModel");

        for (auto &[key, val] : light.asGroup()) {
            if (key == "name")
                continue;
            if (!modelObj->setAttribute(key, val))
                throw RayTracer::Errors::PluginError("Can't set model: " + key);
        }
        modelObj->display();
        models.push_back(std::make_shared<Models::Model>(std::make_shared<RayTracer::PluginsManager>(loader), modelObj));
    }
    return models;
}

std::map<std::string, std::shared_ptr<RayTracer::Material>> RayTracer::Parsing::Parser::createMaterials(void)
{
    Object materialConfig = this->_root.get("materials");
    std::map<std::string, std::shared_ptr<Material>> materials;

    for (int i = 0; i < materialConfig.length(); i++) {
        Object materialObj = materialConfig.get()[i];
        Object reflection = materialObj.get("reflection");
        Object refraction = materialObj.get("refraction");

        std::shared_ptr<Material> material = MaterialBuilder()
                                            .addModels(this->createModels(materialObj))
                                            .addReflection(reflection.get("reflectivity"), reflection.get("fuzz"))
                                            .addRefraction(refraction.get("refractivity"), refraction.get("ior"))
                                            .addTransparency(materialObj.get("transparency"))
                                            .build();

        material->display();
        materials.emplace(materialObj.get("name"), material);
    }
    return materials;
}

std::map<std::string, std::shared_ptr<RayTracer::Texture>> RayTracer::Parsing::Parser::createTextures(void)
{
    Object textureConfig = this->_root.get("textures");
    std::map<std::string, std::shared_ptr<Texture>> textures;

    for (int i = 0; i < textureConfig.length(); i++) {
        Object textureObj = textureConfig.get()[i];

        std::shared_ptr<Texture> texture = TextureBuilder()
                                            .addType(textureObj.get("type"))
                                            .build();

        for (auto &[key, val] : textureObj.asGroup()) {
            if (key == "name" || key == "type")
                continue;
            if (!texture->setAttribute(key, val))
                throw RayTracer::Errors::PluginError("Can't set texture: " + key);
        }
        texture->display();
        textures.emplace(textureObj.get("name"), texture);
    }
    return textures;
}

std::shared_ptr<RayTracer::Scene> RayTracer::Parsing::Parser::createScene(void)
{
    Object sceneConfig = this->_root.get("scene");

    return SceneBuilder()
            .addCamera(this->createCamera())
            .addLights(this->createLights())
            .addMaterials(this->createMaterials())
            .addTextures(this->createTextures())
            .addAmbient(sceneConfig.get("ambient"))
            .addDepth(sceneConfig.get("depth"))
            .addPrimitives(this->createPrimitives())
            .addBackgroundColor(sceneConfig.get("color").asColor())
            .addAntialiasingN(sceneConfig.get("antialiasingN"))
            .addAmbientOcclusion(sceneConfig.get("ambientOcclusion"))
            .addColorBleedStrength(sceneConfig.get("colorBleedStrength"))
            .addShadingDetail(sceneConfig.get("shadingDetail"))
            .build();
}
