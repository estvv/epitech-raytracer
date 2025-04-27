/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Parser
*/

#pragma once

// Libraries
#include <libconfig.h++>

// Headers
#include "Scene.hpp"
#include "Camera.hpp"
#include "Errors.hpp"
#include "SceneBuilder.hpp"
#include "SphereBuilder.hpp"
#include "CylinderBuilder.hpp"
#include "CameraBuilder.hpp"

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
            RayTracer::Scene createScene(void);
            RayTracer::Camera createCamera(void);
            std::vector<std::shared_ptr<RayTracer::IObjects3D>> createObjects(void);

        private:
            libconfig::Config _cfg;
    };
};
