/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Config
*/

#pragma once

// Libraries
#include <libconfig.h++>
#include <string>
#include <iostream>

// Headers
#include "Errors.hpp"

namespace RayTracer
{
    class Config {
        public:
            // Constructor
            Config(const std::string &filepath);

            // Destructor
            ~Config() = default;

            // Methods
            const libconfig::Setting &get(const std::string &path) const;
            libconfig::Setting &get(const std::string &path);

        private:
            libconfig::Config _cfg;
    };
};
