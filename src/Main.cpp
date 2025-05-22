/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Main
*/

#include "../include/reception/reception.hpp"
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

void printUsage(const std::string &programName)
{
    std::cout
        << "Usage: " << programName
        << " <cooking_time_multiplier> <cooks_per_kitchen> <ingredient_regen_time_ms>"
        << std::endl;
}

bool isValidFloat(const char *str)
{
    char *endptr = nullptr;
    strtof(str, &endptr);
    return *endptr == '\0';
}

bool isValidInt(const char *str)
{
    char *endptr = nullptr;
    strtol(str, &endptr, 10);
    return *endptr == '\0';
}

int main(int argc, char *argv[])
{
    if (argc != 4) {
        printUsage(argv[0]);
        return 84;
    }

    if (!isValidFloat(argv[1])) {
        std::cerr << "Error: cooking_time_multiplier must be a valid number"
                  << std::endl;
        return 84;
    }
    float cookingTimeMultiplier = atof(argv[1]);
    if (cookingTimeMultiplier < 0) {
        std::cerr << "Error: cooking_time_multiplier must be non-negative"
                  << std::endl;
        return 84;
    }

    if (!isValidInt(argv[2])) {
        std::cerr << "Error: cooks_per_kitchen must be a valid integer"
                  << std::endl;
        return 84;
    }
    int numCooksPerKitchen = atoi(argv[2]);
    if (numCooksPerKitchen <= 0) {
        std::cerr << "Error: cooks_per_kitchen must be positive" << std::endl;
        return 84;
    }

    if (!isValidInt(argv[3])) {
        std::cerr << "Error: ingredient_regen_time_ms must be a valid integer"
                  << std::endl;
        return 84;
    }
    int regenerationTimeMs = atoi(argv[3]);
    if (regenerationTimeMs <= 0) {
        std::cerr << "Error: ingredient_regen_time_ms must be positive"
                  << std::endl;
        return 84;
    }

    Reception reception(cookingTimeMultiplier, numCooksPerKitchen,
        regenerationTimeMs);
    reception.start();

    return 0;
}
