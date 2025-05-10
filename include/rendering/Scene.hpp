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
    class Material;

    class Scene
    {
        public:
            // Constructors
            Scene(std::shared_ptr<Camera> camera, std::vector<std::shared_ptr<Primitive>> primitives, std::vector<std::shared_ptr<Light>> lights, std::map<std::string, std::shared_ptr<Material>> material, double ambient, double diffuse, const Color &backgroundColor);
            Scene(const Scene &scene);
            Scene(Scene &&scene);

            // Destructors
            ~Scene();

            // Operators
            Scene &operator=(const Scene &scene);
            Scene &operator=(Scene &&scene);

            // Getters
            std::shared_ptr<Camera> getCamera(void) const;
            const std::vector<std::shared_ptr<Primitive>> &getPrimitives(void) const;
            const std::vector<std::shared_ptr<Light>> &getLights(void) const;
            const std::map<std::string, std::shared_ptr<Material>> &getMaterials(void) const;
            double getAmbient(void) const;
            double getDiffuse(void) const;
            const Color &getBackgroundColor(void) const;

        private:
            double _ambient;
            double _diffuse;
            std::shared_ptr<Camera> _camera;
            std::vector<std::shared_ptr<Light>> _lights;
            std::vector<std::shared_ptr<Primitive>> _primitives;
            std::map<std::string, std::shared_ptr<Material>> _materials;
            Color _backgroundColor;
    };
};
