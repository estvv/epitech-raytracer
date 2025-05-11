/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rendering
*/

#pragma once

// Libraries
#include <iostream>
#include <fstream>

// Headers
#include "Scene.hpp"
#include "Color.hpp"
#include "Sphere.hpp"
#include "Logger.hpp"
#include "Lambert.hpp"
#include "Tracer.hpp"

namespace RayTracer
{
    class Rendering
    {
        public:
            // Constructors
            Rendering();

            // Destructors
            ~Rendering();

            // Methods
            void write_color(std::ofstream &ofs, RayTracer::Color color);
            void render(const std::shared_ptr<Scene> &scene, const std::string &filepath);

        private:
    };
};
