/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Reception - Version avec réutilisation des IDs
*/

#ifndef RECEPTION_HPP_
#define RECEPTION_HPP_

#include "IPC.hpp"
#include "Kitchen.hpp"
#include "OrderParser.hpp"
#include "Process.hpp"
#include <climits>
#include <memory>
#include <string>
#include <thread>
#include <vector>

class KitchenInfo {
public:
    KitchenInfo(int kitchenId);
    ~KitchenInfo();

    std::unique_ptr<Process> process;
    std::unique_ptr<IPC> ipc;
    int id;
    int currentLoad;

private:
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
    void cleanKitchen();

    int getNextAvailableKitchenId();

    KitchenInfo *findBestKitchen();
    void checkKitchenMessages();
};

#endif /* !RECEPTION_HPP_ */
