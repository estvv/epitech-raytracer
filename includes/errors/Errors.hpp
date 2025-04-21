/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Errors
*/

#pragma once
#pragma once

// Libraries
#include <stdexcept>
#include <string>

class Errors : virtual public std::exception
{
    public:
        // Constructors
        Errors(const std::string &error);
        Errors(const char *error);

        // Destructors
        ~Errors();

        // Methods
        const char *what() const throw();

    private:
        std::string _errorMessage;
};
