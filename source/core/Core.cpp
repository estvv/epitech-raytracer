/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Core
*/

#include "Core.hpp"

// Functions
std::string getOutputFile(const std::string &cfg, const std::string &extension)
{
    std::filesystem::path input(cfg);
    std::filesystem::path outputDir = "./screenshots";
    std::filesystem::path filename = input.stem();

    return (outputDir / (filename.string() + extension)).string();
}

// Constructors
RayTracer::Core::Core(const std::string &input, const std::string &output, const std::string &graph, const std::string &preview)
{
    this->_input = input;
    if (output == "") {
        this->_output = getOutputFile(input, ".ppm");
    } else {
        this->_output = output;
    }
    this->_graph = graph;
    this->_preview = preview;
}

// Destructors
RayTracer::Core::~Core()
{
}

// Methods
int RayTracer::Core::process(void)
{
    std::shared_ptr<Scene> scene;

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

    Render render = Render(this->_output);

    if (this->_graph == "true")
        render.graphicRendering(scene);
    else
        render.imageRendering(scene);

    std::regex pattern(".ppm$");

    std::system(std::string("magick " + this->_output + " " + std::regex_replace(this->_output, pattern, ".png")).c_str());
    std::system(std::string("rm " + this->_output).c_str());
    return 0;
}
