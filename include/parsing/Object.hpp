/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Object
*/

#pragma once

// Libraries
#include <libconfig.h++>

// Headers
#include "Color.hpp"
#include "Point2D.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Errors.hpp"

namespace RayTracer
{
    namespace Parsing
    {
        class Object
        {
            public:
                // Constructors
                Object(libconfig::Setting &setting);

                // Destructors
                ~Object() = default;

                // Operators
                operator int(void) const;
                operator double(void) const;
                operator bool(void) const;
                operator std::string(void) const;

                // Getters
                libconfig::Setting &get(void);
                Object get(const std::string &key);

                // Methods
                int length(void) const;
                Color asColor(const std::string &kr, const std::string &kg, const std::string &kb) const;
                Math::Point2D asPoint2D(const std::string &kx, const std::string &ky) const;
                Math::Point3D asPoint3D(const std::string &kx, const std::string &ky, const std::string &kz) const;
                Math::Vector3D asVector3D(const std::string &kx, const std::string &ky, const std::string &kz) const;

            private:
                libconfig::Setting &_setting;
        };
    };
};
