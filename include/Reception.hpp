/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Reception
*/

#ifndef RECEPTION_HPP_
#define RECEPTION_HPP_

#pragma once
#include "IPC.hpp"
#include "Kitchen.hpp"
#include "OrderParser.hpp"
#include "Process.hpp"
#include <memory>
#include <string>
#include <thread>
#include <vector>

struct KitchenInfo {
    std::unique_ptr<Process> process;
    std::unique_ptr<IPC> ipc;
    int id;
    int currentLoad;

    KitchenInfo(int kitchenId) : id(kitchenId), currentLoad(0)
    {
    }
};

class Reception {
public:
    Reception(double timeMultiplier, int cooksPerKitchen, int restockTime);
    ~Reception();

    void run();

private:
    double _timeMultiplier;
    int _cooksPerKitchen;
    int _restockTime;

    std::vector<std::unique_ptr<KitchenInfo>> _kitchens;
    int _nextKitchenId;

    void processCommand(const std::string &command);
    void handleOrder(const std::string &orderStr);
    void showStatus();
    void createKitchen();
    void distributePizzas(const std::vector<std::shared_ptr<Pizza>> &pizzas);
    int findBestKitchen() const;
    void cleanupDeadKitchens();
    bool sendPizzaToKitchen(int kitchenIndex, std::shared_ptr<Pizza> pizza);
    void updateKitchenLoad();
};
#endif /* !RECEPTION_HPP_ */
