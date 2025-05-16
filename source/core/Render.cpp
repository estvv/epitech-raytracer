/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Render
*/

// Headers
#include "Render.hpp"

// Constructors
RayTracer::Render::Render(const std::string &output) : _image(output)
{
    this->_stop = false;
    this->_restart = false;
    this->_progress = 0;
    Logger::debug("Render [" + Logger::coloring("Initialized", MY_GREEN) + "]");
}

// Destructors
RayTracer::Render::~Render()
{
    Logger::debug("Render [" + Logger::coloring("Destroyed", MY_RED) + "]");
}

// Getters
bool RayTracer::Render::getRestart(void) const
{
    return this->_restart;
}

sf::Image RayTracer::Render::getDisplayedImage(void) const
{
    return this->_imageDisplayed;
}

// Observer
void RayTracer::Render::attach(std::shared_ptr<IProgressObserver> observer)
{
    this->_observers.push_back(observer);
}

void RayTracer::Render::detach(std::shared_ptr<IProgressObserver> observer)
{
    this->_observers.erase(std::remove(this->_observers.begin(), this->_observers.end(), observer),this->_observers.end());
}

void RayTracer::Render::notifyObservers(int percentage)
{
    for (auto &observer : this->_observers)
        observer->update(percentage);
}

// Methods
void RayTracer::Render::progress(double width, double height)
{
    int percentage = (this->_progress * 100) / (width * height);
    static int lastPrinted = -1;

    if (percentage < 0 || percentage > 100) {
        lastPrinted = 0;
        percentage = 0;
    }
    if (percentage <= 100 && percentage != lastPrinted) {
        lastPrinted = percentage;
        this->notifyObservers(percentage);
    }
}

void RayTracer::Render::imageRendering(const std::shared_ptr<Scene> &scene)
{
    std::shared_ptr<Camera> cam = scene->getCamera();
    Math::Point2D resolution = cam->getResolution();
    double width = resolution.getX();
    double height = resolution.getY();
    Tracer tracer(scene);

    this->_imageDisplayed.resize({static_cast<unsigned int>(width), static_cast<unsigned int>(height)});
    this->_image.init(width, height);
    std::thread renderThread(&Render::createThreadPool, this, scene);
    renderThread.join();
    this->_image.save();
}

void RayTracer::Render::graphicRendering(const std::shared_ptr<Scene> &scene, const std::shared_ptr<sf::RenderWindow> &window, const std::string &input)
{
    double width = scene->getCamera()->getResolution().getX();
    double height = scene->getCamera()->getResolution().getY();
    sf::Texture texture;

    this->_imageDisplayed.resize({static_cast<unsigned int>(width), static_cast<unsigned int>(height)});
    this->_image.init(width, height);

    if (!texture.loadFromImage(this->_imageDisplayed))
        throw Errors::ArgumentError("Can't load image.");

    sf::Sprite sprite(texture);
    std::thread renderThread(&Render::createThreadPool, this, scene);

    this->_input = input;
    this->_inputLastChanged = std::filesystem::last_write_time(input);

    while (window->isOpen()) {
        while (const std::optional event = window->pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                this->_stop = true;
                window->close();
            }
            if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                    this->_stop = true;
                    window->close();
                }
                if (keyPressed->scancode == sf::Keyboard::Scancode::R) {
                    this->_restart = true;
                    this->_stop = true;
                }
            }
        }
        if (this->hasSceneChanged()) {
            Logger::debug("Scene reloading...");
            this->_stop = true;
            renderThread.join();
            RayTracer::Parsing::Parser parser(this->_input);
            std::shared_ptr<Scene> newScene = parser.createScene();
            newScene->getCamera()->setResolution(scene->getCamera()->getResolution());
            this->_restart = false;
            this->_stop = false;
            if (renderThread.joinable())
                renderThread.join();
            this->_thread_pool.clear();
            renderThread = std::thread(&Render::createThreadPool, this, newScene);
            Logger::debug("Scene finished");
        }
        if (!this->_stop) {
            {
                std::lock_guard<std::mutex> lock(this->_displayMutex);
                texture.update(this->_imageDisplayed);
            }
        } else {
            window->setFramerateLimit(60);
        }
        window->draw(sprite);
        window->display();
        if (this->_restart)
            break;
    }
    renderThread.join();
}

bool RayTracer::Render::hasSceneChanged(void)
{
    auto currentWriteTime = std::filesystem::last_write_time(this->_input);

    if (currentWriteTime != this->_inputLastChanged) {
        this->_inputLastChanged = currentWriteTime;
        return true;
    }
    return false;
}

void RayTracer::Render::preview(const std::shared_ptr<Scene> &scene, const std::shared_ptr<sf::RenderWindow> &window)
{
    double width = scene->getCamera()->getResolution().getX();
    double height = scene->getCamera()->getResolution().getY();
    sf::Texture texture;

    this->_imageDisplayed.resize({static_cast<unsigned int>(width), static_cast<unsigned int>(height)});
    this->_image.init(width, height);

    std::thread renderThread(&Render::createThreadPool, this, scene);
    renderThread.join();

    if (!texture.loadFromImage(this->_imageDisplayed))
        throw Errors::ArgumentError("Can't load image.");

    sf::Sprite sprite(texture);

    window->clear();
    window->draw(sprite);
    window->display();
}

void RayTracer::Render::createThreadPool(const std::shared_ptr<Scene> &scene)
{
    unsigned int threadCounter = std::thread::hardware_concurrency();
    std::shared_ptr<Camera> cam = scene->getCamera();
    unsigned int height = static_cast<unsigned int>(cam->getResolution().getY());

    for (unsigned int i = 0; i < threadCounter; ++i) {
        unsigned int startY = i * (height / threadCounter);
        unsigned int stopY = 0;

        if (i == threadCounter - 1)
            stopY = height;
        else
            stopY = startY + (height / threadCounter);

        this->_thread_pool.emplace_back(&Render::worker, this, scene, startY, stopY);
    }

    for (auto &thread : this->_thread_pool)
        thread.join();
    this->_stop = false;
}

// Returns a random offset between :  [(i / n), ((i + 1) / N)]
double jitter(int i, int n)
{
    return (i + (rand() / (RAND_MAX + 1.0))) / n;
}

void RayTracer::Render::worker(const std::shared_ptr<Scene> &scene, unsigned int startY, unsigned int stopY)
{
    std::shared_ptr<Camera> cam = scene->getCamera();
    Math::Point2D resolution = cam->getResolution();
    double width = resolution.getX();
    double height = resolution.getY();
    Tracer tracer(scene);

    this->progress(width, height);

    for (unsigned int y = startY; y < stopY; y++) {
        for (unsigned int x = 0; x < width; x++) {
            if (this->_stop)
                return;

            RayTracer::Color finalColor(0, 0, 0);
            if (scene->getAntialiasingN() != 0) {
                Color hit(0, 0, 0);
                Color miss(0, 0, 0);

                for (int i = 0; i < scene->getAntialiasingN(); i++) {
                    for (int j = 0; j < scene->getAntialiasingN(); j++) {
                        Ray ray = cam->ray((x + jitter(j, scene->getAntialiasingN())) / width, (y + jitter(i, scene->getAntialiasingN())) / height);
                        Result res = tracer.trace(nullptr, ray, 0);

                        if (!res.isHit()) {
                            miss += tracer.getSkyColor(ray);
                        } else {
                            hit += res.getColor();
                        }
                    }
                }
                finalColor = ((hit * scene->getAmbient()) + miss) *  1.0 / (scene->getAntialiasingN() * scene->getAntialiasingN());
            } else {
                Ray ray = cam->ray(x / width, y / height);
                Result res = tracer.trace(nullptr, ray, 0);

                if (!res.isHit())
                    finalColor += tracer.getSkyColor(ray);
                else
                    finalColor = res.getColor() * scene->getAmbient();
            }

            this->_image.append(finalColor, x, y);
            this->_progress += 1;
            this->progress(width, height);

            {
                std::lock_guard<std::mutex> lock(_displayMutex);
                this->_imageDisplayed.setPixel(
                    {x, y},
                    sf::Color (
                        static_cast<std::uint8_t>(this->_image.getBuffer()[y * width + x].getRed()),
                        static_cast<std::uint8_t>(this->_image.getBuffer()[y * width + x].getGreen()),
                        static_cast<std::uint8_t>(this->_image.getBuffer()[y * width + x].getBlue()),
                        255
                    )
                );
            }
        }
    }
    this->progress(width, height);
}
