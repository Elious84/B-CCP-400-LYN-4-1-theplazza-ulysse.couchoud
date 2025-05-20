/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Mutex
*/

#include "../include/Mutex.hpp"

Mutex::Mutex()
{
}

Mutex::~Mutex()
{
}

void Mutex::lock()
{
    _m.lock();
}

bool Mutex::trylock()
{
    return _m.try_lock();
}

void Mutex::unlock()
{
    _m.unlock();
}