/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Errors
*/

#pragma once

// Libraries
#include <stdexcept>
#include <string>

#pragma once

#include <stdexcept>
#include <string>

namespace RayTracer
{
    namespace Errors
    {
        class ParsingError : public std::runtime_error
        {
            public:
                ParsingError(const std::string &msg);
        };

        class FileNotFound : public ParsingError
        {
            public:
                FileNotFound(const std::string &filepath);
        };

        class ConfigError : public std::runtime_error
        {
            public:
                ConfigError(const std::string &msg);
        };

        class MissingAttributeError : public ParsingError
        {
            public:
                MissingAttributeError(const std::string &attribute);
        };

        class BadTypeError : public ParsingError
        {
            public:
                BadTypeError(const std::string &attribute, const std::string &expectedType);
        };

        class PluginError : public std::runtime_error
        {
            public:
                PluginError(const std::string &msg);
        };

        class ArgumentError : public std::runtime_error
        {
            public:
                ArgumentError(const std::string &msg);
        };

        class MissingArgument : public ArgumentError
        {
            public:
                MissingArgument(const std::string &attribute);
        };
    }
}
