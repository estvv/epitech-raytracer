/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** AttributesManager
*/

#pragma once

// Libraries
#include <functional>
#include <map>
#include <string>

// Headers
#include "Object.hpp"

namespace RayTracer
{
    class AttributesManager
    {
        public:
            // Methods
            void registerAttribute(const std::string &key, std::function<void(const Parsing::Object &)> setter);
            bool setAttribute(const std::string &key, const Parsing::Object &value);

        private:
            std::map<std::string, std::function<void(const Parsing::Object )>> _setters;
    };
}
