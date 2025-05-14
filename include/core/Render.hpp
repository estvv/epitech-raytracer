/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Render
*/

#pragma once

// Libraries
#include <iostream>
#include <thread>
#include <atomic>
#include <mutex>
#include <unistd.h>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

// Headers
#include "Scene.hpp"
#include "Color.hpp"
#include "Sphere.hpp"
#include "Logger.hpp"
#include "Lambert.hpp"
#include "Tracer.hpp"
#include "Image.hpp"
#include "Button.hpp"

namespace RayTracer
{
    class Render
    {
        public:
            // Constructors
            Render(const std::string &output);

            // Destructors
            ~Render();

            // Getters
            bool getRestart(void) const;

            // Methods
            void progress(double width, double height);
            void graphicRendering(const std::shared_ptr<Scene> &scene, const std::shared_ptr<sf::RenderWindow> &window);
            void imageRendering(const std::shared_ptr<Scene> &scene);
            void createThreadPool(const std::shared_ptr<Scene> &scene);
            void worker(const std::shared_ptr<Scene> &scene, unsigned int startY, unsigned int stopY);

        private:
            Image _image;
            std::atomic<bool> _stop;
            std::atomic<int> _progress;
            sf::Image _imageDisplayed;
            std::mutex _displayMutex;
            bool _restart;
            std::vector<std::thread> _thread_pool;
    };
};
