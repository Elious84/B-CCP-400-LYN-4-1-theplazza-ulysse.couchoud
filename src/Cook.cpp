/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Cook
*/

#include "../include/Cook.hpp"
#include <iostream>
#include <thread>

Cook::Cook(int id, double timeMultiplier, int kitchenId)
    : _id(id), _kitchenId(kitchenId), _timeMultiplier(timeMultiplier), _isBusy(false)
{
}

bool Cook::isBusy() const
{
    return _isBusy;
}

int Cook::getId() const
{
    return _id;
}

void Cook::cookPizza(std::shared_ptr<Pizza> pizza)
{
    _isBusy = true;

    auto cookingTime = std::chrono::milliseconds(static_cast<long long>(
        pizza->getCookingTime().count() * _timeMultiplier));

    std::cout << "Kitchen " << _kitchenId << ": Cook " << _id << " started cooking " << pizza->getTypeName()
              << " " << pizza->getSizeName() << std::endl;

    simulateCooking(cookingTime);

    std::cout << "Kitchen " << _kitchenId << ": Cook " << _id << " finished cooking " << pizza->getTypeName()
              << " " << pizza->getSizeName() << std::endl;

    _isBusy = false;
}

void Cook::simulateCooking(std::chrono::milliseconds cookingTime)
{
    std::this_thread::sleep_for(cookingTime);
}
