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

// Headers
#include "Scene.hpp"
#include "Camera.hpp"
#include "Errors.hpp"
#include "SceneBuilder.hpp"
#include "SphereBuilder.hpp"
#include "CylinderBuilder.hpp"
#include "PlaneBuilder.hpp"
#include "CameraBuilder.hpp"
#include "ILights.hpp"
#include "Directional.hpp"

namespace RayTracer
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
            std::vector<std::shared_ptr<RayTracer::IObjects>> createObjects(void);
            std::vector<std::shared_ptr<RayTracer::ILights>> createLights(void);

        private:
            libconfig::Config _cfg;
    };
};
