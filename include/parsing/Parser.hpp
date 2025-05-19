/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Parser
*/

#pragma once

// Libraries
#include <libconfig.h++>
#include <string.h>
#include <ostream>
#include <tuple>
#include <functional>
#include <map>

// Headers
#include "Scene.hpp"
#include "Camera.hpp"
#include "Errors.hpp"

// Config
#include "Root.hpp"
#include "Object.hpp"

// Factories
#include "APluginFactory.hpp"
#include "PrimitiveFactory.hpp"
#include "LightFactory.hpp"
#include "ModelFactory.hpp"

// Builders
#include "SceneBuilder.hpp"
#include "CameraBuilder.hpp"
#include "MaterialBuilder.hpp"
#include "TextureBuilder.hpp"

// Plugins
#include "Primitive.hpp"
#include "Light.hpp"
#include "Material.hpp"
#include "ChessBoardTexture.hpp"
#include "Model.hpp"

namespace RayTracer
{
    namespace Parsing
    {
        class Parser
        {
            public:
                // Constructors
                Parser(const std::string &filepath);

                // Destructors
                ~Parser();

                // Methods
                std::shared_ptr<Scene> createScene(void);
                std::shared_ptr<Camera> createCamera(void);
                std::vector<std::shared_ptr<Primitive>> createPrimitives(void);
                std::vector<std::shared_ptr<Light>> createLights(void);
                std::map<std::string, std::shared_ptr<Material>> createMaterials(void);
                std::map<std::string, std::shared_ptr<Texture>> createTextures(void);
                std::vector<std::shared_ptr<Models::Model>> createModels(Object modelsConfig);

            private:
                Root _root;
        };
    };
};
