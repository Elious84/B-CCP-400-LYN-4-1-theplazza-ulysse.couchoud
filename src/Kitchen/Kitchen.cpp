/*
** EPITECH PROJECT, 2024
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Kitchen.cpp
*/

#include "Kitchen/Kitchen.hpp"
#include "ThreadPool.hpp"

void Kitchen::threadCook(std::shared_ptr<bool> is_open, Reception &reception, std::shared_ptr<Storage> storage, std::shared_ptr<IPizza> pizza)
{
    std::vector<Ingredient> ingredient = pizza->getIngredients();

    while (!storage->ingredientAvailable(ingredient)) {};

    time_t deadline = NOW + std::chrono::microseconds(static_cast<int64_t>(pizza->getBakingTime() * reception.getMultiplier() * 1000000));
    while (true)
        if (NOW >= deadline)
            break;
    reception.toggleLock();
    reception._outPizzas.push_back(pizza);
    reception.toggleLock();
    *is_open = false;
}

void Kitchen::threadKitchen(std::shared_ptr<bool> is_open, Reception &reception, std::shared_ptr<Storage> storage)
{
    ThreadPool cooks;
    std::vector<std::shared_ptr<bool>> is_opens;
    time_t deadline = UPDATE_TIME;

    while (true) {
        if (NOW >= deadline) {
            cooks.release();
            *is_open = false;
            return;
        }

        storage->toggleLock();
        auto pizza = storage->popPizza();
        if (pizza != nullptr) {
            deadline = UPDATE_TIME;
            cooks.add(threadCook, is_opens.back(), std::ref(reception), storage, pizza);
        }
        storage->toggleLock();
        for (int i = 0; i < is_opens.size(); i++) {
            if (!*is_opens[i]) {
                deadline = UPDATE_TIME;
                cooks.remove(i);
                is_opens.erase(is_opens.begin() + i);
            }
        }
    }
}
