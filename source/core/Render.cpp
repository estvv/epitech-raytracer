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

void RayTracer::Render::graphicRendering(const std::shared_ptr<Scene> &scene)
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
