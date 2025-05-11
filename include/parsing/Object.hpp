/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Object
*/

#pragma once

// Libraries
#include <libconfig.h++>
#include <vector>
#include <map>
#include <any>

// Headers
#include "Color.hpp"
#include "Point2D.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Errors.hpp"
#include "Axis.hpp"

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
                operator Color(void) const;
                operator Math::Point3D(void) const;
                operator Math::Vector3D(void) const;
                operator Math::Axis(void) const;

                // Getters
                libconfig::Setting &get(void);
                Object get(const std::string &key);

                // Methods
                int length(void) const;
                libconfig::Setting::Type getType(void) const;
                std::map<std::string, Object> asGroup(void) const;
                std::vector<std::pair<std::string, Object>> getProperties(void) const;

                Color asColor(void) const;
                Color asColor(const std::string &kr, const std::string &kg, const std::string &kb) const;
                Math::Point2D asPoint2D(void) const;
                Math::Point2D asPoint2D(const std::string &kx, const std::string &ky) const;
                Math::Point3D asPoint3D(void) const;
                Math::Point3D asPoint3D(const std::string &kx, const std::string &ky, const std::string &kz) const;
                Math::Vector3D asVector3D(void) const;
                Math::Vector3D asVector3D(const std::string &kx, const std::string &ky, const std::string &kz) const;

            private:
                libconfig::Setting &_setting;
        };
    };
};
