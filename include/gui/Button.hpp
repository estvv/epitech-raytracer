/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Button
*/

#pragma once

// Libraries
#include <SFML/Graphics.hpp>
#include <SFML/Config.hpp>
#include <SFML/System.hpp>
#include <SFML/Network.hpp>

// Headers
#include "Errors.hpp"

namespace RayTracer
{
    namespace GUI
    {
        class Button
        {
            public:
                // Constructors
                Button(std::string text, sf::Vector2f size, sf::Vector2f position, int outlineThickness);

                // Destructors
                ~Button();

                // Setters
                void setColor(sf::Color defaultColor, sf::Color hoverColor, sf::Color pressedColor, sf::Color textColor, sf::Color outlineColor);

                // Methods
                void draw(std::shared_ptr<sf::RenderWindow> window);
                bool click(sf::Vector2i mouseClick);

            private:
                sf::Font _font;
                std::string _text;
                sf::RectangleShape _rect;
                sf::Color _defaultColor;
                sf::Color _hoverColor;
                sf::Color _pressedColor;
                sf::Color _textColor;
                sf::Color _outlineColor;
                bool _hover;
                bool _clicked;
                int _sizeFont;
                int _outlineThickness;
        };
    };
};
