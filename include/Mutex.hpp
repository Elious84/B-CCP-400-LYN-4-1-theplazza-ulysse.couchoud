/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Mutex
*/

#pragma once

#include <mutex>
#include "IMutex.hpp"

class Mutex : public IMutex {
public:
    Mutex();
    ~Mutex();
    void lock() override;
    void unlock() override;
    bool trylock() override;
private:
    std::mutex _m;
};
