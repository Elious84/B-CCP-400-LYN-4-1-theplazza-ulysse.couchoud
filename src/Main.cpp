/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Main
*/

#include <string>
#include <iostream>
#include <memory>
#include <vector>
#include <map>
#include <fstream>
#include <pthread.h>
#include <thread>
#include <mutex>
#include "../include/IMutex.hpp"
#include "../include/Mutex.hpp"

void incrementCounter(int &number, IMutex &mutex)
{
    mutex.lock();
    for (int i = 0; i < 3; i++){
        number += 1;
    }
    mutex.unlock();
}

int main()
{
    int number = 1;
    std::vector<std::thread> threads;
    Mutex mutex;

    for (int i = 0; i < 3; i++){
        threads.push_back(std::thread(incrementCounter, std::ref(number), std::ref(mutex)));
    }
    for (std::size_t i = 0; i < threads.size(); i++){
        threads.at(i).join();
    }

    std::cout << "final number: " << number << std::endl;
    return 0;
}
