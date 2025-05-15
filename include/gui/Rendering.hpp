/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rendering
*/

#pragma once

// Headers
#include "IScreen.hpp"
#include "Scene.hpp"
#include "Render.hpp"
#include "Parser.hpp"
#include "ProgressObserver.hpp"

namespace RayTracer
{
    namespace GUI
    {
        class Rendering : public IScreen
        {
            public:
                // Constructors
                Rendering(const std::string &input, const std::string &output);

                // Methods
                int run(const std::shared_ptr<sf::RenderWindow> &window, std::shared_ptr<Scene> scene) override;

            private:
                std::string _input;
                std::string _output;
        };
    };
};
