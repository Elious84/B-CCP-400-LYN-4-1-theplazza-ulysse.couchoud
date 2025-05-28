/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Cook
*/

#include "Cook.hpp"
#include "IPC.hpp"

#include <iostream>
#include <thread>
#include <mutex>

Cook::Cook(int id, double timeMultiplier, int kitchenId) : _id(id), _kitchenId(kitchenId), _timeMultiplier(timeMultiplier), _isBusy(false) {}

bool Cook::checkIngredient(std::shared_ptr<Pizza> pizza, std::map<Ingredient, int> stocks, std::mutex &stockMutex)
{
    std::scoped_lock<std::mutex> lock(stockMutex);

    for (const auto &pizza_ingredient : pizza->getIngredients())
        if (stocks[pizza_ingredient] <= 0)
            return false;
    for (const auto pizza_ingredient : pizza->getIngredients())
        stocks[pizza_ingredient] -= 1;
    return true;
}

bool Cook::isBusy() const
{
    return _isBusy;
}

int Cook::getId() const
{
    return _id;
}

void Cook::cookPizza(std::shared_ptr<Pizza> pizza, IPC &ipc, std::map<Ingredient, int> &stock, std::mutex &stockMutex)
{
    _isBusy = true;

    while (!checkIngredient(pizza, stock, stockMutex)) {}

    std::cout << "Cook " << _id << " started cooking " << pizza->getTypeName() << " " << pizza->getSizeName() << std::endl;
    std::cout << "Kitchen " << _kitchenId << ": Cook " << _id << " started cooking " << pizza->getTypeName()
              << " " << pizza->getSizeName() << std::endl;

    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<long long>(pizza->getCookingTime().count() * _timeMultiplier)));

    std::cout << "Cook " << _id << " finished cooking " << pizza->getTypeName() << " " << pizza->getSizeName() << std::endl;

    std::string message = "[RECEPTION]: Order ready: " + pizza->getTypeName() + " " + pizza->getSizeName();
    try {
        std::cout << message << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Failed to send message: " << e.what() << std::endl;
    }
    std::cout << "Kitchen " << _kitchenId << ": Cook " << _id << " finished cooking " << pizza->getTypeName()
              << " " << pizza->getSizeName() << std::endl;

    _isBusy = false;
}
