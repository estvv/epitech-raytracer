/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Argument
*/

#pragma once

// Libraries
#include <any>
#include <iostream>

class Argument
{
    public:
        // Constructors
        Argument(const std::string &shortFlag, const std::string &longFlag = "", const std::string &help = "", const std::any &defaultValue = std::any());
        Argument(const Argument &argument);
        Argument(Argument &&argument);

        // Destructors
        ~Argument();

        // Getters
        const std::string &getShortFlag(void) const;
        const std::string &getLongFlag(void) const;
        const std::string &getHelp(void) const;
        std::any &getValue(void);

        // Setters
        void setValue(const std::any &value);

        // Operators
        Argument &operator=(const Argument &argument);
        Argument &operator=(Argument &&argument);

    private:
        std::string _shortFlag;
        std::string _longFlag;
        std::string _help;
        std::any _value;
};
