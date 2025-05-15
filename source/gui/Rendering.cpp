/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rendering
*/

#include "Rendering.hpp"

// Methods
RayTracer::GUI::Rendering::Rendering(const std::string &input, const std::string &output)
{
    this->_input = input;
    this->_output = output;
}

int RayTracer::GUI::Rendering::run(const std::shared_ptr<sf::RenderWindow> &window, std::shared_ptr<Scene> scene)
{
    RayTracer::Render renderer(this->_output);

    renderer.attach(std::make_shared<ProgressObserver>());
    window->setFramerateLimit(1);
    if (scene == nullptr) {
        try {
            RayTracer::Parsing::Parser parser(this->_input);

            scene = parser.createScene();
        } catch (const RayTracer::Errors::ParsingError &e) {
            std::cerr << e.what() << std::endl;
            return 84;
        } catch (const RayTracer::Errors::ConfigError &e) {
            std::cerr << e.what() << std::endl;
            return 84;
        } catch (const RayTracer::Errors::PluginError &e) {
            std::cerr << e.what() << std::endl;
            return 84;
        }
    }
    renderer.graphicRendering(scene, window, this->_input);
    if (renderer.getRestart())
        return 0;
    return -1;
}
