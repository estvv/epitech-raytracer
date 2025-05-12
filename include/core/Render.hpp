/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Render
*/

#pragma once

// Libraries
#include <iostream>

// Headers
#include "Scene.hpp"
#include "Color.hpp"
#include "Sphere.hpp"
#include "Logger.hpp"
#include "Lambert.hpp"
#include "Tracer.hpp"
#include "Image.hpp"

namespace RayTracer
{
    class Render
    {
        public:
            // Constructors
            Render(const std::string &output);

            // Destructors
            ~Render();

            // Methods
            void progress(int x, int y, double width, double height);
            void graphicRendering(const std::shared_ptr<Scene> &scene);
            void imageRendering(const std::shared_ptr<Scene> &scene);

        private:
            Image _image;
    };
};
