/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Cook
*/

#ifndef COOK_HPP_
#define COOK_HPP_

#pragma once
#include "Pizza.hpp"
#include <atomic>
#include <chrono>
#include <memory>

class Cook {
public:
    Cook(int id, double timeMultiplier);
    ~Cook() = default;

    void cookPizza(std::shared_ptr<Pizza> pizza);
    bool isBusy() const
    {
        return _isBusy;
    }
    int getId() const
    {
        return _id;
    }

private:
    int _id;
    double _timeMultiplier;
    std::atomic<bool> _isBusy;

    void simulateCooking(std::chrono::milliseconds cookingTime);
};

#endif /* !COOK_HPP_ */
