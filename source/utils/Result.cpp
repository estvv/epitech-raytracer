/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Result
*/

#include "Result.hpp"

// Constructors
RayTracer::Result::Result()
{
    this->_color = Color(0, 0, 0);
    this->_hit = std::make_shared<Hit>();
    this->_isHit = false;
}

RayTracer::Result::Result(const Color &col, const std::shared_ptr<Hit> &hit, bool isHit)
{
    this->_color = col;
    this->_hit = hit;
    this->_isHit = isHit;
}

// Destructors
RayTracer::Result::~Result()
{
}

// Getters
const RayTracer::Color &RayTracer::Result::getColor(void) const
{
    return this->_color;
}

const std::shared_ptr<RayTracer::Hit> &RayTracer::Result::getHit(void) const
{
    return this->_hit;
}

bool RayTracer::Result::isHit(void) const
{
    return this->_isHit;
}
