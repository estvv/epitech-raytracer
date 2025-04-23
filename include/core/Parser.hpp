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
            RayTracer::Camera getCamera(void);
            RayTracer::Scene getScene(void);

        private:
            libconfig::Config _cfg;
    };
};
