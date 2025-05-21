/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** reception
*/

#include "reception/reception.hpp"

void Reception::toggleLock()
{
    if (this->_is_lock)
        this->_mutex.unlock();
    else
        this->_mutex.lock();
    this->_is_lock = !this->_is_lock;
}

float Reception::getMultiplier() const
{
    return this->cookingMultiplier;
}

int Reception::getRegenTime() const
{
    return this->regenerationTime;
}