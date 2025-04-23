/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** DLLoader
*/

#include "DLLoader.hpp"

// Constructors
DLLoader::DLLoader(const std::string fileName) : _filename(fileName)
{
    this->_content = dlopen(fileName.c_str(), RTLD_LAZY);
    Logger::debug("Try to open library " + Logger::coloring(this->_filename, MY_ORANGE) + ".");

    if (!this->_content)
        throw Errors(dlerror());

    Logger::debug("Library " + Logger::coloring(this->_filename, MY_ORANGE) + " is " + Logger::coloring("opened", MY_GREEN) + ".");
}

// Destructors
DLLoader::~DLLoader()
{
    if (dlclose(this->_content) == 0)
        Logger::debug("Library " + Logger::coloring(this->_filename, MY_ORANGE) + " is " + Logger::coloring("destroyed", MY_RED) + ".");
    this->_content = NULL;
}

