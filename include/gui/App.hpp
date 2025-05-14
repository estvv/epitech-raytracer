/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** App
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "IScreen.hpp"
#include "Menu.hpp"
#include "Rendering.hpp"

namespace RayTracer
{
    namespace GUI
    {
        class App
        {
            public:
                // Constructors
                App(const std::shared_ptr<Scene> &scene, const std::string &input, const std::string &output);

                // Getters
                std::string getInput(void) const;
                std::string getOutput(void) const;

                // Methods
                void run(void);

            private:
                std::shared_ptr<sf::RenderWindow> _window;
                std::vector<std::shared_ptr<IScreen>> _screens;
                int _currentScreen;
                std::string _input;
                std::string _output;
                std::shared_ptr<Scene> _scene;
        };
    };
};
