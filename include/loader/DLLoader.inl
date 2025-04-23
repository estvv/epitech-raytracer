/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** DLLoader
*/

#pragma once

// Libraries
#include <memory>
#include <iostream>

// Methods
template<class T>
std::unique_ptr<T> DLLoader::getInstance(const std::string &funcName)
{
    std::unique_ptr<T>(*my_func)();

    my_func = reinterpret_cast<std::unique_ptr<T>(*)()>(dlsym(this->_content, funcName.c_str()));

    if (!my_func)
        throw Errors(std::string(this->_filename) + ": is not a correct module.");
    return my_func();
}
