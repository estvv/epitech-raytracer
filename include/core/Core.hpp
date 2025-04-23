/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Core
*/

#pragma once

// Libraries
#include <iostream>

// Headers
#include "Parser.hpp"
#include "Rendering.hpp"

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
            Parser _parser;
            Rendering _render;
    };
};
