/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Config
*/

#pragma once

// Libraries
#include <libconfig.h++>

// Headers
#include "Object.hpp"

namespace RayTracer
{
    namespace Parsing
    {
        class Root
        {
            public:
                // Constructors
                Root() = default;
                Root(const std::string &cfgPath, const std::string &includePath);

                // Destructors
                ~Root() = default;

                // Methods
                void load(const std::string &cfgPath, const std::string &includePath);
                Object get(const std::string &path);

            private:
                libconfig::Config _cfg;
        };
    };
};
