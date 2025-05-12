/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Image
*/

#pragma once

// Libraries
#include <fstream>

// Headers
#include "Color.hpp"
#include "Logger.hpp"

class Image
{
    public:
        // Constructors
        Image(std::string filepath);

        // Destructors
        ~Image();

        // Methods
        void init(double width, double height);
        void write(RayTracer::Color color);

    private:
        std::ofstream _ofs;
};
