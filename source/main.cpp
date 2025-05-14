/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** main
*/

// Libraries
#include <iostream>

// Headers
#include "Core.hpp"
#include "ArgumentParser.hpp"

int main(int ac, char *av[])
{
    if (ac == 1)
        return 84;

    ArgumentParser parser("raytracer");

    parser.addArgument("-i", "--input", "Filepath to the input cfg file.", std::string(""))
          .addArgument("-o", "--output", "Filepath output to the input cfg file.", std::string(""))
          .addArgument("-g", "--graph", "Boolean to graphical mode.", std::string("true"))
          .addArgument("-p", "--preview", "Boolean to preview state.", std::string("false"));

    try {
        parser.parseArguments(ac, av);
    } catch (RayTracer::Errors::MissingAttributeError &e) {
        parser.printHelp();
        return 84;
    }

    if (parser.getHelp()) {
        parser.printHelp();
        return 0;
    }

    RayTracer::Core core(std::any_cast<std::string>(parser.getArgument("-i").getValue()),
                         std::any_cast<std::string>(parser.getArgument("-o").getValue()),
                         std::any_cast<std::string>(parser.getArgument("-g").getValue()),
                         std::any_cast<std::string>(parser.getArgument("-p").getValue()));

    return core.process();
}
