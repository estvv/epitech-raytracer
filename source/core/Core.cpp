/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Core
*/

#include "Core.hpp"

// Constructors
RayTracer::Core::Core(const std::string &input, const std::string &output, const std::string &graph)
{
    this->_input = input;
    if (output == "") {
        this->_output = formatOutputFile(input, ".ppm");
    } else {
        this->_output = output;
    }
    this->_graph = graph;
    Logger::debug("Core [" + Logger::coloring("Initialized", MY_GREEN) + "]");
}

// Destructors
RayTracer::Core::~Core()
{
    Logger::debug("Core [" + Logger::coloring("Destroyed", MY_RED) + "]");
}

// Methods
int RayTracer::Core::process(void)
{
    std::shared_ptr<Scene> scene;

    try {
        RayTracer::Parsing::Parser parser(this->_input);

        scene = parser.createScene();
    } catch (const RayTracer::Errors::ParsingError &e) {
        if (this->_graph == "false") {
            std::cerr << e.what() << std::endl;
            return 84;
        }
        scene = nullptr;
    } catch (const RayTracer::Errors::ConfigError &e) {
        if (this->_graph == "false") {
            std::cerr << e.what() << std::endl;
            return 84;
        }
        scene = nullptr;
    } catch (const RayTracer::Errors::PluginError &e) {
        if (this->_graph == "false") {
            std::cerr << e.what() << std::endl;
            return 84;
        }
        scene = nullptr;
    }

    if (this->_graph == "true") {
        GUI::App app(scene, this->_input, this->_output);

        app.run();
        this->_output = app.getOutput();
    } else {
        Render render = Render(this->_output);

        render.attach(std::make_shared<ProgressObserver>());
        render.imageRendering(scene);
    }
    if (this->_output != "" && this->_graph != "true")
        std::system(std::string("magick " + this->_output + " " + std::regex_replace(this->_output, std::regex(".ppm"), ".png")).c_str());
    return 0;
}
