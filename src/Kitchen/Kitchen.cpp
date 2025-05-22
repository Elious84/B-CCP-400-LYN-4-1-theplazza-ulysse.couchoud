/*
** EPITECH PROJECT, 2024
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Kitchen.cpp
*/

#include "Kitchen/Kitchen.hpp"
#include "ThreadPool.hpp"
#include <iostream>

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

void Kitchen::updateIngredient(std::vector<std::shared_ptr<Storage>> &storages, std::mutex &storage_mutex, Reception &reception)
{
    while (true) {
        std::chrono::microseconds duration(reception.getRegenTime());
        std::this_thread::sleep_for(duration);

        for (auto &storage : storages) {
            storage->toggleLock();
            storage_mutex.lock();
            for (int i = 0; i < 9; i++) {
                if (storage->getIngredients()[i] < 5) {
                    storage->addIngredient(static_cast<Ingredient>(i));
                }
            }
            storage->toggleLock();
            storage_mutex.unlock();
        }
        std::cout << "[THREAD] ingredients updated\n" << std::endl;
    }
}

void Kitchen::terminateKitchen(std::vector<std::shared_ptr<Storage>> &storages, std::mutex &storage_mutex, Reception &reception, ThreadPool &cooks, std::vector<std::shared_ptr<bool>> &is_opens)
{
    while (true) {
        reception.toggleLock();
        storage_mutex.lock();
        for (int i = 0; i < is_opens.size(); i++) {
            if (!*is_opens[i]) {
                cooks.remove(i);
                is_opens.erase(is_opens.begin() + i);
                storages.erase(storages.begin() + i);
                std::cout << "[THREAD] a kitchen closed (thread killed)\n" << std::endl;
                i = 0;
            }
        }
        for (auto &outPizza : reception._outPizzas)
            std::cout << "[THREAD] a pizza is ready: " << PizzaTypeToString(outPizza->getType()) << " " << PizzaSizeToString(outPizza->getSize()) << std::endl;
        reception._outPizzas.clear();
        reception.toggleLock();
        storage_mutex.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}