/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** App
*/

// Headers
#include "App.hpp"

// Constructors
RayTracer::GUI::App::App(const std::shared_ptr<Scene> &scene, const std::string &input, const std::string &output)
{
    this->_scene = scene;
    this->_input = input;
    this->_output = output;
    this->_currentScreen = 0;
    this->_window = std::make_shared<sf::RenderWindow>(sf::VideoMode::getDesktopMode(), "RayTracer", sf::Style::Default);
    if (this->_input == "")
        this->_screens.push_back(std::make_shared<Menu>());
    else
        this->_screens.push_back(std::make_shared<Rendering>(this->_input, this->_output));
}

// Getters
std::string RayTracer::GUI::App::getInput(void) const
{
    return this->_input;
}

std::string RayTracer::GUI::App::getOutput(void) const
{
    return this->_output;
}

// Methods
void RayTracer::GUI::App::run(void)
{
    while (this->_currentScreen >= 0) {
        if (this->_currentScreen >= static_cast<int>(this->_screens.size()))
            break;

        int next = this->_screens[this->_currentScreen]->run(this->_window, this->_scene);

        if (this->_currentScreen == 0 && next == 1) {
            std::shared_ptr<Menu> menu = std::static_pointer_cast<Menu>(this->_screens[this->_currentScreen]);
            this->_output = menu->getOutputFile();
            this->_screens.push_back(std::make_shared<Rendering>(menu->getSelectedFile(), menu->getOutputFile()));
        } else if (this->_currentScreen == 1 && next == 0) {
            this->_screens.pop_back();
        }

        this->_currentScreen = next;
        if (!this->_window->isOpen())
            break;
    }
}
