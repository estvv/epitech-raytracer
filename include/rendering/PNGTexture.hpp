/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PNGTexture
*/

#pragma once

// Libraries
#include <memory>
#include <vector>

// Headers
#include "AttributesManager.hpp"
#include "Texture.hpp"
#include "Color.hpp"
#include "Point3D.hpp"


namespace RayTracer
{
    class PNGTexture : public RayTracer::Texture
    {
        public:
            // Constructors
            PNGTexture();
            PNGTexture(std::string filePath);

            // Destructors
            ~PNGTexture();

            // Getters
            Color getColorAtUV(double u, double v) const;
            std::string getFilepath(void) const;
            std::vector<unsigned char> getPixel(void) const;

            // Setters
            void setFilepath(std::string path);
            void setType(std::string type);

            // Methods
            void display(void) const;

            // Attributes
            void initAttributes(void);
            bool setAttribute(const std::string &key, Parsing::Object value);

        private:
            std::string _filepath;
            double _width;
            double _height;
            int _chanel;
            std::string _type;
            std::vector<unsigned char> _pixels;
            AttributesManager _setter;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const PNGTexture &texture);
};
