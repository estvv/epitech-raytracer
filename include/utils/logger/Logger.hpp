/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Logger
*/

#pragma once

// Libraries
#include <iostream>
#include <chrono>
#include <iomanip>
#include <ctime>

// Macros
#define MY_RESET   "\033[0m"
#define MY_RED     "\033[31m"
#define MY_GREEN   "\033[32m"
#define MY_ORANGE  "\033[33m"
#define MY_BLUE    "\033[34m"
#define MY_GRAY    "\033[90m"

class Logger
{
    public:
        // Colors Methods
        static const std::string coloring(const std::string &msg, const char *COLOR);

        // Times Methods
        static std::string getTimestamp(void);

        // Methods
        static void info(const std::string &msg);
        static void info(const std::stringstream &ss);
        static void debug(const std::string &msg);
        static void warn(const std::string &msg);
        static void error(const std::string &msg);
};

// Functions
template <typename T>
static std::string toString(const T &myclass);

// Templates
#include "Logger.tpp"
