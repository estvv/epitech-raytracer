/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Argument
*/

#include "Argument.hpp"

// Constructors
Argument::Argument(const std::string &shortFlag, const std::string &longFlag, const std::string &help, const std::any &defaultValue)
{
    this->_shortFlag = shortFlag;
    this->_longFlag = longFlag;
    this->_help = help;
    this->_value = defaultValue;
}

Argument::Argument(const Argument &argument)
{
    this->_shortFlag = argument._shortFlag;
    this->_longFlag = argument._longFlag;
    this->_help = argument._help;
    this->_value = argument._value;
}

Argument::Argument(Argument &&argument)
{
    this->_shortFlag = argument._shortFlag;
    this->_longFlag = argument._longFlag;
    this->_help = argument._help;
    this->_value = argument._value;
}

// Destructors
Argument::~Argument()
{
}

// Operators
Argument &Argument::operator=(const Argument &argument)
{
    this->_shortFlag = argument._shortFlag;
    this->_longFlag = argument._longFlag;
    this->_help = argument._help;
    this->_value = argument._value;
    return *this;
}

Argument &Argument::operator=(Argument &&argument)
{
    this->_shortFlag = argument._shortFlag;
    this->_longFlag = argument._longFlag;
    this->_help = argument._help;
    this->_value = argument._value;
    return *this;
}

// Getters
const std::string &Argument::getShortFlag(void) const
{
    return this->_shortFlag;
}

const std::string &Argument::getLongFlag(void) const
{
    return this->_longFlag;
}

const std::string &Argument::getHelp(void) const
{
    return this->_help;
}

std::any &Argument::getValue(void)
{
    return this->_value;
}

// Setters
void Argument::setValue(const std::any &value)
{
    this->_value = value;
}
