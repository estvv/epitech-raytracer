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

// Builders
#include "SceneBuilder.hpp"
#include "CameraBuilder.hpp"
#include "PluginsManager.hpp"

// Plugins
#include "Primitive.hpp"
#include "Light.hpp"
#include "Material.hpp"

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
                std::vector<Primitive> createPrimitives(void);
                std::vector<Light> createLights(void);
                std::map<std::string, Material> createMaterials(void);

            private:
                Root _root;
        };
    };
};
