/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ProgressObserver
*/

#pragma once

// Libraries
#include <iostream>

// Headers
#include "IProgressObserver.hpp"
#include "Logger.hpp"

namespace RayTracer
{
    class ProgressObserver : virtual public IProgressObserver
    {
        public:
            // Methods
            void update(int percentage);
    };
};
