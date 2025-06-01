/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Cook - Version corrigée
*/

#ifndef COOK_HPP_
#define COOK_HPP_

#include "IPC.hpp"
#include "Pizza.hpp"
#include <atomic>
#include <chrono>
#include <map>
#include <memory>
#include <mutex>

class Cook {
public:
    Cook(int id, double timeMultiplier, int kitchenId);
    ~Cook() = default;

    void cookPizza(std::shared_ptr<Pizza> pizza, IPC &ipc,
        std::map<Ingredient, int> &stock, std::mutex &stockMutex);

    bool isBusy() const;
    int getId() const;

private:
    int _id;
    int _kitchenId;
    double _timeMultiplier;
    std::atomic<bool> _isBusy;

    bool checkIngredient(std::shared_ptr<Pizza> pizza,
        std::map<Ingredient, int> &stock, std::mutex &stockMutex);
    void simulateCooking(std::chrono::milliseconds cookingTime);
};

#endif /* !COOK_HPP_ */
