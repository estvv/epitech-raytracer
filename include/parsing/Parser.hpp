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
#include "PluginsLoader.hpp"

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
                std::shared_ptr<RayTracer::Scene> createScene(void);
                std::shared_ptr<RayTracer::Camera> createCamera(void);
                std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::IPrimitives>>> createObjects(void);
                std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> createLights(void);

            private:
                Root _root;
        };
    };
};
