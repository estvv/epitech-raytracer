/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Result
*/

#pragma once

#include "Color.hpp"
#include "Hit.hpp"

namespace RayTracer
{
    class Hit;
    class Result
    {
        public:
            // Constructors
            Result();
            Result(const Color &col, const std::shared_ptr<Hit> &hit, bool isHit);

            // Destructors
            ~Result();

            // Getters
            const Color &getColor(void) const;
            const std::shared_ptr<Hit> &getHit(void) const;
            bool isHit(void) const;

        private:
            Color _color;
            bool _isHit;
            std::shared_ptr<Hit> _hit;
    };
};
