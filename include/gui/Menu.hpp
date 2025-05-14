/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Menu
*/

#pragma once
#include "IScreen.hpp"
#include <vector>
#include <string>
#include <filesystem>
#include <SFML/Graphics.hpp>

// Functions
std::string formatOutputFile(const std::string &cfg, const std::string &extension);

namespace RayTracer
{
    namespace GUI
    {
        class Menu : public IScreen
        {
            public:
                // Constructors
                Menu();

                // Methods
                void updateEntryList(void);
                std::string getOutputFile(void) const;
                std::string getSelectedFile(void) const;
                int run(const std::shared_ptr<sf::RenderWindow> &window, std::shared_ptr<Scene> scene) override;

            private:
                int _selected;
                std::filesystem::path _currentPath;
                std::vector<std::filesystem::directory_entry> _entries;
        };
    };
};
