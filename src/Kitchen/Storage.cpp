/*
** EPITECH PROJECT, 2024
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Storage.cpp
*/

#include "Kitchen/Storage.hpp"

std::shared_ptr<IPizza> Storage::popPizza()
{
    this->_mutex.lock();
    if (this->_pizzas.empty())
        return nullptr;
    auto pizza = this->_pizzas.back();
    this->_pizzas.pop_back();
    this->_mutex.unlock();
    return pizza;
}

void Storage::pushPizza(std::shared_ptr<IPizza> pizza)
{
    this->_mutex.lock();
    this->_pizzas.push_back(pizza);
    this->_mutex.unlock();
}

void Storage::addIngredient(Ingredient ingredient)
{
    this->_mutex.lock();
    this->_ingredients[ingredient]++;
    this->_mutex.unlock();
}

bool Storage::removeIngredient(Ingredient ingredient)
{
    if (this->_ingredients[ingredient] == 0)
        return false;
    this->_mutex.lock();
    this->_ingredients[ingredient]--;
    this->_mutex.unlock();
    return true;
}