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

int main(int ac, char **argv)
{
    if (ac == 1)
        return 84;

    RayTracer::Core core(argv[1]);

    return core.process();
}
