/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Logger
*/

// Headers
#include "Logger.hpp"

// Colors Methods Colors
const std::string Logger::coloring(const std::string &msg, const char *COLOR)
{
    return std::string(COLOR) + msg + MY_RESET;
}

// Times Methods Times
std::string Logger::getTimestamp(void)
{
    std::ostringstream oss;
    std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());

    oss << "[" << std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S") << "]\t";
    return oss.str();
}

// Methods
void Logger::info(const std::string &msg)
{
    std::cout << Logger::coloring(Logger::getTimestamp(), MY_GRAY) << MY_GREEN << "[INFO]\t" << MY_RESET << msg << std::endl;
}

void Logger::debug(const std::string &msg)
{
    std::cout << Logger::coloring(Logger::getTimestamp(), MY_GRAY) << MY_BLUE << "[DEBUG]\t" << MY_RESET << msg << std::endl;
}

void Logger::warn(const std::string &msg)
{
    std::cout << Logger::coloring(Logger::getTimestamp(), MY_GRAY) << MY_ORANGE << "[WARN]\t" << MY_RESET << msg << std::endl;
}

void Logger::error(const std::string &msg)
{
    std::cerr << Logger::coloring(Logger::getTimestamp(), MY_GRAY) << MY_RED << "[ERROR]\t" << MY_RESET << msg << std::endl;
}
