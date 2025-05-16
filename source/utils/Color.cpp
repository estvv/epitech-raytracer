/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Color
*/

// Headers
#include "Color.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const Color &color)
{
	return os << "(Color: " << color.getRed() << ", " << color.getGreen() << ", " << color.getBlue() << ")";
}

// Constructors
RayTracer::Color::Color()
{
	this->_r = 0;
	this->_g = 0;
	this->_b = 0;
}

RayTracer::Color::Color(double rgb)
{
	this->_r = rgb;
	this->_g = rgb;
	this->_b = rgb;
}

RayTracer::Color::Color(double r, double g, double b)
{
	this->_r = r;
	this->_g = g;
	this->_b = b;
}

RayTracer::Color::Color(const RayTracer::Color &color)
{
	this->_r = color._r;
	this->_g = color._g;
	this->_b = color._b;
}

// Destructors
RayTracer::Color::~Color()
{
}

// Operators
RayTracer::Color &RayTracer::Color::operator=(const RayTracer::Color &color)
{
	this->_r = color._r;
	this->_g = color._g;
	this->_b = color._b;
	return *this;
}

bool RayTracer::Color::operator==(const Color &color) const
{
	return this->_r == color._r && this->_g == this->_g && this->_b == color._b;
}

bool RayTracer::Color::operator!=(const Color &color) const
{
	return this->_r != color._r || this->_g != this->_g || this->_b != color._b;
}

RayTracer::Color RayTracer::Color::operator+(const Color &color) const
{
	return RayTracer::Color(this->_r + color._r, this->_g + color._g, this->_b + color._b);
}

RayTracer::Color &RayTracer::Color::operator+=(const Color &color)
{
	this->_r += color._r;
	this->_g += color._g;
	this->_b += color._b;
	return *this;
}

RayTracer::Color RayTracer::Color::operator-(const Color &color) const
{
	return RayTracer::Color(this->_r - color._r, this->_g - color._g, this->_b - color._b);
}

RayTracer::Color &RayTracer::Color::operator-=(const Color &color)
{
	this->_r -= color._r;
	this->_g -= color._g;
	this->_b -= color._b;
	return *this;
}

RayTracer::Color RayTracer::Color::operator*(const Color &color) const
{
	return RayTracer::Color(this->_r * color._r, this->_g * color._g, this->_b * color._b);
}

RayTracer::Color &RayTracer::Color::operator*=(const Color &color)
{
	this->_r *= color._r;
	this->_g *= color._g;
	this->_b *= color._b;
	return *this;
}

RayTracer::Color RayTracer::Color::operator/(const Color &color) const
{
	return RayTracer::Color(this->_r / color._r, this->_g / color._g, this->_b / color._b);
}

RayTracer::Color &RayTracer::Color::operator/=(const Color &color)
{
	this->_r /= color._r;
	this->_g /= color._g;
	this->_b /= color._b;
	return *this;
}

RayTracer::Color RayTracer::Color::operator+(double value) const
{
	return RayTracer::Color(this->_r + value, this->_g + value, this->_b + value);
}

RayTracer::Color &RayTracer::Color::operator+=(double value)
{
	this->_r += value;
	this->_g += value;
	this->_b += value;
	return *this;
}

RayTracer::Color RayTracer::Color::operator-(double value) const
{
	return RayTracer::Color(this->_r - value, this->_g - value, this->_b - value);
}

RayTracer::Color &RayTracer::Color::operator-=(double value)
{
	this->_r -= value;
	this->_g -= value;
	this->_b -= value;
	return *this;
}

RayTracer::Color RayTracer::Color::operator*(double value) const
{
	return RayTracer::Color(this->_r * value, this->_g * value, this->_b * value);
}

RayTracer::Color &RayTracer::Color::operator*=(double value)
{
	this->_r *= value;
	this->_g *= value;
	this->_b *= value;
	return *this;
}

RayTracer::Color RayTracer::Color::operator/(double value) const
{
	return RayTracer::Color(this->_r / value, this->_g / value, this->_b / value);
}

RayTracer::Color &RayTracer::Color::operator/=(double value)
{
	this->_r /= value;
	this->_g /= value;
	this->_b /= value;
	return *this;
}

// Getters
double RayTracer::Color::getRed(void) const
{
	return this->_r;
}

double RayTracer::Color::getGreen(void) const
{
	return this->_g;
}

double RayTracer::Color::getBlue(void) const
{
	return this->_b;
}

// Methods
void RayTracer::Color::clamp(double min, double max)
{
	this->_r = std::clamp(this->_r, min, max);
	this->_g = std::clamp(this->_g, min, max);
	this->_b = std::clamp(this->_b, min, max);
}
