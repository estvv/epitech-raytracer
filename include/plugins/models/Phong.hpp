/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Phong
*/

#pragma once

// Libraries
#include <string>
#include <ostream>
#include <memory>

// Headers
#include "IModels.hpp"
#include "Object.hpp"
#include "AttributesManager.hpp"
#include "Logger.hpp"

namespace RayTracer
{
    namespace Models
    {
        class Phong : public virtual IModels
        {
            public:
                // Constructors
                Phong();
                Phong(double specularStrength, double shininess);

                // Destructors
                ~Phong();

                // Getters
                double getSpecularStrength(void) const;
                double getShininess(void) const;
                std::string getType(void) const;

                // Setters
                void setSpecularStrength(double specularStrength);
                void setShininess(double shininess);

                // Methods
                Color compute(const ModelInfos &infos) const;
                void display(void) const;

                // Attributes
                void initAttributes(void);
                bool setAttribute(const std::string &key, Parsing::Object value);

            private:
                double _specularStrength;
                double _shininess;
                AttributesManager _setter;
        };

        // Functions
        std::ostream &operator<<(std::ostream &os, const Phong &lambert);
    };
};
