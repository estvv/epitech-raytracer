/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Lambert
*/

#pragma once

// Libraries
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
        class Lambert : public virtual IModels
        {
            public:
                // Constructors
                Lambert();

                // Destructors
                ~Lambert();

                // Attributes
                void initAttributes(void);
                bool setAttribute(const std::string &key, Parsing::Object value);

                // Getters
                std::string getType(void) const;
                double getExposure(void) const;

                //Setters
                void setExposure(double);

                // Methods
                Color compute(const ModelInfos &infos) const;
                void display(void) const;

            private:
                AttributesManager _setter;
                double _exposure;
        };

        // Functions
        // std::ostream &operator<<(std::ostream &os, const Lambert &lambert);
    };
};
