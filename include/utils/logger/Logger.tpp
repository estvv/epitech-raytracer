/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Logger
*/

// Libraries
#include <iostream>
#include <sstream>
#include <string>

// Functions
template <typename T>
static std::string toString(const T &value)
{
    std::ostringstream oss;
    oss << value;
    return oss.str();
}
