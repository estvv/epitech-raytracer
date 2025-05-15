/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ProgressObserver
*/

#include "ProgressObserver.hpp"

// Methods
void RayTracer::ProgressObserver::update(int percentage)
{
    Logger::debug("Render [" + Logger::coloring(std::to_string(percentage) + "%", MY_ORANGE) + "]");
}
