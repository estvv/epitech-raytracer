/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Image
*/

#pragma once

// Libraries
#include <fstream>
#include <vector>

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

        // Getters
        const std::vector<RayTracer::Color> &getBuffer(void) const;

        // Methods
        void init(double width, double height);
        void write(RayTracer::Color color);
        void append(RayTracer::Color color, int x, int y);
        void save(void);

    private:
        double _width;
        double _height;
        std::ofstream _ofs;
        std::string _filepath;
        std::vector<RayTracer::Color> _buffer;
};
