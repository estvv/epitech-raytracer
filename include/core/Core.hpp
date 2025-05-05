/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Core
*/

#pragma once

// Libraries
#include <iostream>
#include <filesystem>

// Headers
#include "Parser.hpp"
#include "Render.hpp"

namespace RayTracer
{
    class Core
    {
        public:
            // Constructors
            Core(const std::string &filepath);

            // Destructors
            ~Core();

            // Methods
            int process(void);

        private:
            std::string _filepath;
            Rendering _render;
    };
};
