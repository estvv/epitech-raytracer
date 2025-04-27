/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Errors
*/

// Headers
#include "Errors.hpp"

// Constructors
Errors::Errors(const std::string &error) : _errorMessage(error)
{
}

Errors::Errors(const char *error) : _errorMessage(error)
{
}

// Destructors
Errors::~Errors()
{
}

// Methods
const char *Errors::what() const throw()
{
    return this->_errorMessage.c_str();
}
