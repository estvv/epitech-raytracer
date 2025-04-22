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
            libconfig::Setting &operator[](const std::string &key);
            const libconfig::Setting &operator[](const std::string &key) const;

        private:
            libconfig::Config _cfg;
    };
};
