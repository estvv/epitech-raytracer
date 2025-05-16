/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IScreen
*/

#pragma once

// Libraries
#include <SFML/Graphics.hpp>

// Headers
#include "Scene.hpp"

namespace RayTracer
{
    namespace GUI
    {
        class IScreen
        {
            public:
                // Destructors
                virtual ~IScreen() = default;

                // Methods
                virtual int run(const std::shared_ptr<sf::RenderWindow> &window, std::shared_ptr<Scene> scene) = 0;
        };
    };
};
