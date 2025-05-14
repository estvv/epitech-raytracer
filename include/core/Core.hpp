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
#include <regex>

// Headers
#include "Parser.hpp"
#include "Render.hpp"
#include "App.hpp"

namespace RayTracer
{
    class Core
    {
        public:
            // Constructors
            Core(const std::string &input, const std::string &output, const std::string &graph, const std::string &preview);

            // Destructors
            ~Core();

            // Methods
            int process(void);

        private:
            std::string _input;
            std::string _output;
            std::string _graph;
            std::string _preview;
    };
};
