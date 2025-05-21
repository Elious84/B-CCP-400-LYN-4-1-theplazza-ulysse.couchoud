/*
** EPITECH PROJECT, 2024
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Storage.cpp
*/

#include "Kitchen/Storage.hpp"

std::shared_ptr<IPizza> Storage::popPizza()
{
    if (this->_pizzas.empty())
        return nullptr;
    auto pizza = this->_pizzas.back();
    this->_pizzas.pop_back();
    return pizza;
}

void Storage::pushPizza(std::shared_ptr<IPizza> pizza)
{
    this->_mutex.lock();
    this->_pizzas.push_back(pizza);
    this->_mutex.unlock();
    this->_contains--;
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

void Storage::toggleLock()
{
    if (this->_is_lock)
        this->_mutex.unlock();
    else
        this->_mutex.lock();
    this->_is_lock = !this->_is_lock;
}

bool Storage::ingredientAvailable(std::vector<Ingredient> ingredient) const
{
    for (auto &it : ingredient) {
        if (this->_ingredients[it] == 0)
            return false;
    }
    return true;
}

std::array<std::atomic<int>, 9> &Storage::getIngredients()
{
    return this->_ingredients;
}