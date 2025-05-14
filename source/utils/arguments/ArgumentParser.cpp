/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ArgumentParser
*/

#include "ArgumentParser.hpp"

// Constructors
ArgumentParser::ArgumentParser(const std::string &progName, const std::string &description)
{
    this->_help = false;
    this->_progName = progName;
    this->_description = description;
}

// Destructors
ArgumentParser::~ArgumentParser()
{
}

// Getters
Argument &ArgumentParser::getArgument(const std::string &shortFlag)
{
    for (auto &arg : this->_arguments)
        if (arg.getShortFlag() == shortFlag) {
            return arg;
    }
    throw RayTracer::Errors::MissingAttributeError(shortFlag);
}

std::any ArgumentParser::getArgumentValue(const std::string &shortFlag)
{
    for (auto &arg : this->_arguments)
        if (arg.getShortFlag() == shortFlag) {
            return arg.getValue();
    }
    throw RayTracer::Errors::MissingAttributeError(shortFlag);
}

bool ArgumentParser::getHelp(void) const
{
    return this->_help;
}

// Setters
void ArgumentParser::setArgumentValue(const std::string &shortFlag, const std::any &value)
{
    this->getArgument(shortFlag).setValue(value);
}

// Methods
bool ArgumentParser::isFlag(const std::string &flag)
{
    return flag.size() >= 2 && flag[0] == '-';
}

void ArgumentParser::printHelp(void)
{
    std::cout << this->_progName << ": " << this->_description << std::endl;

    for (auto &arg : this->_arguments)
        std::cout << "\t[" << arg.getShortFlag() << "/" << arg.getLongFlag() << "]: " << arg.getHelp() << std::endl;
}

ArgumentParser &ArgumentParser::addArgument(const std::string &shortFlag, const std::string &longFlag, const std::string &help, const std::any &defaultValue)
{
    this->_arguments.emplace_back(Argument(shortFlag, longFlag, help, defaultValue));
    return *this;
}

void ArgumentParser::parseArguments(int ac, char *av[])
{
    for (int i = 1; i < ac; i++) {
        if (this->isFlag(av[i]) && (std::string(av[i]) == "-h" || std::string(av[i]) == "--help")) {
            this->_help = true;
            break;
        }
        if (this->isFlag(av[i]) && i + 1 >= ac)
            throw RayTracer::Errors::MissingAttributeError(av[i]);
        if (this->isFlag(av[i]) && i + 1 < ac) {
            this->setArgumentValue(std::string(av[i]), std::string(av[i + 1]));
        }
    }
}
