/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** AttributesManager
*/

#include "AttributesManager.hpp"

// Methods
void RayTracer::AttributesManager::registerAttribute(const std::string &key, std::function<void(const Parsing::Object &)> setter)
{
    this->_setters[key] = setter;
}

bool RayTracer::AttributesManager::setAttribute(const std::string &key, const Parsing::Object &value)
{
    auto it = this->_setters.find(key);

    if (it != this->_setters.end()) {
        it->second(value);
        return true;
    }
    return false;
}
