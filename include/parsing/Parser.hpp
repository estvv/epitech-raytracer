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

// Headers
#include "Scene.hpp"
#include "Camera.hpp"
#include "Errors.hpp"

// Config
#include "Root.hpp"
#include "Object.hpp"

// Builders
#include "SceneBuilder.hpp"
#include "SphereBuilder.hpp"
#include "CylinderBuilder.hpp"
#include "PlaneBuilder.hpp"
#include "CameraBuilder.hpp"

#include "Sphere.hpp"
#include "Plane.hpp"
#include "Cylinder.hpp"
#include "Directional.hpp"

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
                std::vector<std::shared_ptr<RayTracer::IPrimitives>> createObjects(void);
                std::vector<std::shared_ptr<RayTracer::ILights>> createLights(void);

            private:
                Root _root;
        };
    };
};
