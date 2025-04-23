/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** DLLoader
*/

#pragma once

// Libraries
#include <memory>
#include <dlfcn.h>
#include <iostream>

// Headers
#include "Errors.hpp"
#include "Logger.hpp"

class DLLoader
{
    public:
        // Constructors
        DLLoader(const std::string fileName);

        // Destructors
        ~DLLoader();

        // Methods
        template<class T>
        std::unique_ptr<T> getInstance(const std::string &funcName);

    private:
        void *_content;
        const std::string _filename;
};

// Templates
#include "DLLoader.inl"
