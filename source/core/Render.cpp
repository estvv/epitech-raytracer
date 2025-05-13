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
    Logger::debug("Render [" + Logger::coloring("Initialized", MY_GREEN) + "]");
}

// Destructors
RayTracer::Render::~Render()
{
}

// Methods
void RayTracer::Render::progress(int x, int y, double width, double height)
{
    double progress = ((y * width + x) / (width * height)) * 100.0;
    static int lastPrinted = -1;
    int current = static_cast<int>(progress);

    if (current != lastPrinted) {
        lastPrinted = current;
        Logger::debug("Render [" + Logger::coloring(std::to_string(current) + "%", MY_ORANGE) + "]");
    }
}

void RayTracer::Render::imageRendering(const std::shared_ptr<Scene> &scene)
{
    std::shared_ptr<Camera> cam = scene->getCamera();
    Math::Point2D resolution = cam->getResolution();
    double width = resolution.getX();
    double height = resolution.getY();
    Tracer tracer(scene);

    this->_image.init(width, height);
    this->progress(0, 0, width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Ray ray = cam->ray(static_cast<double>(x) / width, static_cast<double>(y) / height);
            Result res = tracer.trace(nullptr, ray, 0);

            if (!res.isHit())
                this->_image.write(tracer.getSkyColor(ray));
            else
                this->_image.write(res.getColor() * scene->getAmbient());

            this->progress(x, y, width, height);
        }
    }
    this->progress(width, height, width, height);
}

void RayTracer::Render::worker(const std::shared_ptr<Scene> &scene, unsigned int startY, unsigned int stopY)
{
    std::shared_ptr<Camera> cam = scene->getCamera();
    Math::Point2D resolution = cam->getResolution();
    double width = resolution.getX();
    double height = resolution.getY();
    Tracer tracer(scene);

    // this->progress(0, 0, width, height);

    for (unsigned int y = startY; y < stopY; y++) {
        for (unsigned int x = 0; x < width; x++) {
            if (this->_stop)
                return;
            Ray ray = cam->ray(static_cast<double>(x) / width, static_cast<double>(y) / height);
            Result res = tracer.trace(nullptr, ray, 0);

            if (!res.isHit())
                this->_image.append(tracer.getSkyColor(ray), x, y);
            else
                this->_image.append(res.getColor() * scene->getAmbient(), x, y);

            {
                std::lock_guard<std::mutex> lock(_displayMutex);
                this->_imageDisplayed.setPixel(
                    {x, y},
                    sf::Color(
                        static_cast<std::uint8_t>(this->_image.getBuffer()[y * width + x].getRed()),
                        static_cast<std::uint8_t>(this->_image.getBuffer()[y * width + x].getGreen()),
                        static_cast<std::uint8_t>(this->_image.getBuffer()[y * width + x].getBlue()),
                        255
                    )
                );
            }
            // this->progress(x, y, width, height);
        }
    }
    // this->progress(width, height, width, height);
}

void RayTracer::Render::createWorkers(const std::shared_ptr<Scene> &scene)
{
    unsigned int threadCounter = std::thread::hardware_concurrency();
    std::shared_ptr<Camera> cam = scene->getCamera();
    int height = static_cast<int>(cam->getResolution().getY());

    for (unsigned int i = 0; i < threadCounter; ++i) {
        unsigned int startY = i * (height / threadCounter);
        unsigned int stopY = 0;

        if (i == threadCounter - 1)
            stopY = height;
        else
            stopY = startY + (height / threadCounter);

        this->_workers.emplace_back(&Render::worker, this, scene, startY, stopY);
    }

    for (auto &thread : this->_workers)
        thread.join();
}

void RayTracer::Render::graphicRendering(const std::shared_ptr<Scene> &scene)
{
    unsigned width = scene->getCamera()->getResolution().getX();
    unsigned height = scene->getCamera()->getResolution().getY();
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "RayTracer", sf::Style::Default);
    sf::Texture texture;

    this->_imageDisplayed.resize({width, height});
    this->_image.init(width, height);

    std::thread renderThread(&Render::createWorkers, this, scene);

    if (!texture.loadFromImage(this->_imageDisplayed))
        throw Errors::ArgumentError("ihadiad");

    sf::Sprite sprite(texture);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                this->_stop = true;
                window.close();
            } else if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                    this->_stop = true;
                    window.close();
                }
            }
        }
        {
            std::lock_guard<std::mutex> lock(this->_displayMutex);
            texture.update(this->_imageDisplayed);
        }
        window.clear();
        window.draw(sprite);
        window.display();
    }
    renderThread.join();
    this->_image.save();
}
