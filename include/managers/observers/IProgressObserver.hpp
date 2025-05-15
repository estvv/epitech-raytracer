/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IProgressObserver
*/

#pragma once

namespace RayTracer
{
    class IProgressObserver
    {
        public:
            // Destructors
            virtual ~IProgressObserver() = default;

            // Methods
            virtual void update(int percentage) = 0;
    };
};
