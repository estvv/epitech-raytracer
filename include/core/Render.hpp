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
#include "Parser.hpp"
#include "IProgressObserver.hpp"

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
            sf::Image getDisplayedImage(void) const;

            // Observer
            void attach(std::shared_ptr<IProgressObserver> observer);
            void detach(std::shared_ptr<IProgressObserver> observer);
            void notifyObservers(int percentage);

            // Methods
            void progress(double width, double height);
            void graphicRendering(const std::shared_ptr<Scene> &scene, const std::shared_ptr<sf::RenderWindow> &window, const std::string &input);
            void imageRendering(const std::shared_ptr<Scene> &scene);
            void createThreadPool(const std::shared_ptr<Scene> &scene);
            void worker(const std::shared_ptr<Scene> &scene, unsigned int startY, unsigned int stopY);
            void preview(const std::shared_ptr<Scene> &scene, const std::shared_ptr<sf::RenderWindow> &window);
            bool hasSceneChanged(void);

        private:
            Image _image;
            bool _restart;
            std::string _input;
            std::atomic<bool> _stop;
            std::mutex _displayMutex;
            sf::Image _imageDisplayed;
            std::atomic<int> _progress;
            std::vector<std::thread> _thread_pool;
            std::filesystem::file_time_type _inputLastChanged;
            std::vector<std::shared_ptr<IProgressObserver>> _observers;
    };
};
