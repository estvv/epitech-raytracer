/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ArgumentParser
*/

#pragma once

// Libraries
#include <vector>
#include <string>

// Headers
#include "Argument.hpp"
#include "Errors.hpp"

class ArgumentParser
{
    public:
        // Constructors
        ArgumentParser(const std::string &progName, const std::string &description = "");

        // Destructors
        ~ArgumentParser();

        // Getters
        Argument &getArgument(const std::string &shortFlag);
        std::any getArgumentValue(const std::string &shortFlag);
        bool getHelp(void) const;

        // Setters
        void setArgumentValue(const std::string &shortFlag, const std::any &value);

        // Methods
        bool isFlag(const std::string &flag);
        void printHelp(void);
        void parseArguments(int ac, char *argv[]);
        ArgumentParser &addArgument(const std::string &shortFlag, const std::string &longFlag = "", const std::string &help = "", const std::any &defaultValue = std::any());

    private:
        std::string _progName;
        std::string _description;
        std::vector<Argument> _arguments;
        bool _help;
};
