/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Menu
*/

#include "Menu.hpp"

// Functions
std::string formatOutputFile(const std::string &cfg, const std::string &extension)
{
    std::filesystem::path input(cfg);
    std::string output = "./screenshots/";
    std::filesystem::path filename = input.stem();

    return output + (filename.string() + extension);
}

// Constructors
RayTracer::GUI::Menu::Menu()
{
    this->_selected = 0;
    this->_currentPath = "./scenes";
    updateEntryList();
}

void RayTracer::GUI::Menu::updateEntryList(void)
{
    this->_entries.clear();

    if (this->_currentPath.has_parent_path())
        this->_entries.emplace_back(std::filesystem::directory_entry(this->_currentPath / ".."));

    for (auto &entry : std::filesystem::directory_iterator(this->_currentPath)) {
        if (entry.is_directory() || entry.path().extension() == ".cfg")
            this->_entries.push_back(entry);
    }

    std::sort(this->_entries.begin(), this->_entries.end(), [](auto &a, auto &b) {
        if (a.is_directory() != b.is_directory())
            return a.is_directory() > b.is_directory();
        return a.path().filename().string() < b.path().filename().string();
    });

    _selected = 0;
}


std::string RayTracer::GUI::Menu::getSelectedFile(void) const
{
    return _entries[_selected].path().string();
}

std::string RayTracer::GUI::Menu::getOutputFile(void) const
{
    return formatOutputFile(_entries[_selected].path().string(), ".ppm");
}

int RayTracer::GUI::Menu::run(const std::shared_ptr<sf::RenderWindow> &window, std::shared_ptr<Scene> scene)
{
    (void)scene;
    sf::Font font;

    window->setFramerateLimit(60);
    if (!font.openFromFile("assets/font.ttf"))
        throw RayTracer::Errors::FileNotFound("assets/font.ttf");

    while (window->isOpen()) {
        std::vector<sf::Text> texts;

        for (std::size_t i = 0; i < this->_entries.size(); ++i) {
            std::string filename = this->_entries[i].path().filename().string();

            if (this->_entries[i].is_directory())
                filename += "/";
            sf::Text text(font, filename, 30);
            text.setPosition(sf::Vector2f(100, 100 + static_cast<float>(i) * 40));
            text.setFillColor(i == static_cast<std::size_t>(_selected) ? sf::Color::Yellow : sf::Color::White);
            texts.push_back(text);
        }

        while (const std::optional event = window->pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window->close();

            else if (const auto *key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->scancode == sf::Keyboard::Scancode::Up)
                    _selected = (_selected - 1 + _entries.size()) % _entries.size();
                else if (key->scancode == sf::Keyboard::Scancode::Down)
                    _selected = (_selected + 1) % _entries.size();
                else if (key->scancode == sf::Keyboard::Scancode::Enter) {
                    if (_entries[_selected].is_directory()) {
                        _currentPath = _entries[_selected].path();
                        updateEntryList();
                    } else {
                        return 1;
                    }
                } else if (key->scancode == sf::Keyboard::Scancode::Backspace) {
                    if (_currentPath.has_parent_path()) {
                        _currentPath = _currentPath.parent_path();
                        updateEntryList();
                    }
                }
            }
        }

        window->clear();
        for (auto &text : texts)
            window->draw(text);
        window->display();
    }

    return -1;
}
