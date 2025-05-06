/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

#pragma once

// Libraries
#include <vector>
#include <memory>
#include <map>

// Headers
#include "Camera.hpp"
#include "PluginsManager.hpp"
#include "Primitive.hpp"
#include "Light.hpp"
#include "Material.hpp"

namespace RayTracer
{
    class Scene
    {
        public:
            // Constructors
            Scene(std::shared_ptr<Camera> camera, std::vector<Primitive> primitives, std::vector<Light> lights, std::map<std::string, Material> material, double ambient, double diffuse);
            Scene(const Scene &scene);
            Scene(Scene &&scene);

            // Destructors
            ~Scene();

            // Operators
            Scene &operator=(const Scene &scene);
            Scene &operator=(Scene &&scene);

            // Getters
            std::shared_ptr<Camera> getCamera(void) const;
            std::vector<Primitive> getPrimitives(void) const;
            std::vector<Light> getLights(void) const;
            std::map<std::string, Material> getMaterials(void) const;
            double getAmbient(void) const;
            double getDiffuse(void) const;

        private:
            double _ambient;
            double _diffuse;
            std::shared_ptr<Camera> _camera;
            std::vector<Light> _lights;
            std::vector<Primitive> _primitives;
            std::map<std::string, Material> _materials;
    };
};
