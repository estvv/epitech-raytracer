/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Button
*/

#include "Button.hpp"

// Constructors
RayTracer::GUI::Button::Button(std::string text, sf::Vector2f size, sf::Vector2f position, int outlineThickness)
{
    if (!this->_font.openFromFile("./assets/font.ttf"))
        throw RayTracer::Errors::FileNotFound("./assets/font.ttf");
    this->_text = text;
    this->_rect = sf::RectangleShape();
    this->_rect.setPosition(position);
    this->_rect.setSize(size);
    this->_rect.setOutlineThickness(outlineThickness);
    this->_outlineThickness = outlineThickness;
}

// Destructors
RayTracer::GUI::Button::~Button()
{
}

// Setters
void RayTracer::GUI::Button::setColor(sf::Color defaultColor, sf::Color hoverColor, sf::Color pressedColor, sf::Color textColor, sf::Color outlineColor)
{
    this->_defaultColor = defaultColor;
    this->_hoverColor = hoverColor;
    this->_pressedColor = pressedColor;
    this->_textColor = textColor;
    this->_outlineColor = outlineColor;
    this->_rect.setOutlineColor(outlineColor);
}

// Methods
void RayTracer::GUI::Button::draw(std::shared_ptr<sf::RenderWindow> window)
{
    if (this->_clicked) {
        this->_rect.setFillColor(this->_pressedColor);
    } else if (this->_hover) {
        this->_rect.setFillColor(this->_hoverColor);
    } else {
        this->_rect.setFillColor(this->_defaultColor);
    }
    sf::Text text = sf::Text(this->_font, this->_text, 30);
    text.setPosition(this->_rect.getPosition());
    text.setFillColor(this->_textColor);
    window->draw(text);
    window->draw(this->_rect);
}

bool RayTracer::GUI::Button::click(sf::Vector2i mouseClick)
{
    if (this->_rect.getTextureRect().contains({mouseClick.x, mouseClick.y})) {
        this->_hover = true;
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
            this->_clicked = true;
        else
            this->_clicked = false;
    } else {
        this->_hover = false;
        this->_clicked = false;
    }
    return this->_clicked;
}
