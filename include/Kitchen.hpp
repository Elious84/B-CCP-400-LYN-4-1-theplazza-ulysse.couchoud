/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Kitchen - Version corrigée
*/

#ifndef KITCHEN_HPP_
#define KITCHEN_HPP_

#pragma once
#include "Cook.hpp"
#include "IPC.hpp"
#include "Pizza.hpp"
#include "ThreadPool.hpp"
#include <atomic>
#include <chrono>
#include <map>
#include <memory>
#include <mutex>
#include <queue>
#include <vector>

class Kitchen {
public:
    Kitchen(int id, int numCooks, double timeMultiplier, int restockTime,
        std::unique_ptr<IPC> ipc);
    ~Kitchen();

    void run();
    bool canAcceptOrder() const;
    void addPizza(std::shared_ptr<Pizza> pizza);
    void displayStatus() const;

    int getId() const
    {
        return _id;
    }
    size_t getCurrentLoad() const;

private:
    int _id;
    int _numCooks;
    double _timeMultiplier;
    int _restockTime;

    std::unique_ptr<IPC> _ipc;
    std::unique_ptr<ThreadPool> _threadPool;
    std::vector<std::unique_ptr<Cook>> _cooks;
    std::queue<std::shared_ptr<Pizza>> _pizzaQueue;

    std::map<Ingredient, int> _stock;
    mutable std::mutex _stockMutex;
    mutable std::mutex _queueMutex;

    std::atomic<bool> _running;
    std::chrono::steady_clock::time_point _lastActivity;

    void initializeStock();
    void restockIngredients();
    bool hasIngredients(const Pizza &pizza) const;
    void consumeIngredients(const Pizza &pizza);
    void processPizzaQueue();
    void checkInactivity();
    void handleIPC();
    void sendStatusResponse();// Nouvelle méthode
};

#endif /* !KITCHEN_HPP_ */
