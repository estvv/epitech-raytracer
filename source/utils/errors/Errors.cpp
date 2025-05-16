/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Errors
*/

// Headers
#include "Errors.hpp"

// Parsing errors
RayTracer::Errors::ParsingError::ParsingError(const std::string &msg): std::runtime_error("ParsingError: " + msg)
{
}

RayTracer::Errors::FileNotFound::FileNotFound(const std::string &filepath) : ParsingError("File Not Found: " + filepath)
{
}

// Config errors
RayTracer::Errors::ConfigError::ConfigError(const std::string &msg): std::runtime_error("ConfigError: " + msg)
{
}

RayTracer::Errors::MissingAttributeError::MissingAttributeError(const std::string &attribute) : ParsingError("Missing attribute: '" + attribute + "'.")
{
}

RayTracer::Errors::BadTypeError::BadTypeError(const std::string &attribute, const std::string &expectedType) : ParsingError("Bad type for attribute '" + attribute + "' (expected: " + expectedType + ").")
{
}

RayTracer::Errors::PluginError::PluginError(const std::string &msg) : std::runtime_error("Plugin error: " + msg)
{
}

// Arguments errors
RayTracer::Errors::ArgumentError::ArgumentError(const std::string &msg): std::runtime_error("ArgumentError: " + msg)
{
}

RayTracer::Errors::MissingArgument::MissingArgument(const std::string &msg): ArgumentError(msg + ": attribute missing.")
{
}
