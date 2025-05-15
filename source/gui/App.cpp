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
    this->_current = 0;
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
    while (this->_window->isOpen() && this->_current >= 0) {
        if (this->_current >= static_cast<int>(this->_screens.size()))
            break;

        int next = this->_screens[this->_current]->run(this->_window, this->_scene);

        if (this->_current == 0 && next == 1) {
            auto menu = std::static_pointer_cast<Menu>(this->_screens[0]);
            this->_output = menu->getOutputFile();
            this->_input = menu->getSelectedFile();
            this->_screens.push_back(std::make_shared<Rendering>(this->_input, this->_output));
        } else if (this->_current == 1 && next == 0) {
            this->_screens.pop_back();
            this->_screens[0] = std::make_shared<Menu>();
        }

        if (!this->_window->isOpen() || next == -1)
            break;

        this->_current = next;
    }
    if (this->_window->isOpen())
        this->_window->close();
}
