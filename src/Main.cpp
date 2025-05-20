/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Main
*/

#include <ostream>
#include <string>
#include <iostream>
#include <memory>
#include <vector>
#include <map>
#include <fstream>
#include <pthread.h>
#include <thread>
#include <mutex>

int main(int argc, char *argv[])
{
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0]
                  << " [multiplier] [cooks_per_kitchen] [stock_regen_time]"
                  << std::endl;
        return 84;
    }

    float cookingMultiplier = std::stof(argv[1]);
    int cooksPerKitchen = std::stoi(argv[2]);
    int regenerationTime = std::stoi(argv[3]);

    std::cout << cookingMultiplier << " " << cooksPerKitchen << " " << regenerationTime << std::endl;

    // Reception reception(cookingMultiplier, cooksPerKitchen, regenerationTime);
    // reception.start();

    return 0;
}
