/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Reception
*/

#include "../include/Reception.hpp"
#include "../include/IPC.hpp"
#include "../include/Kitchen.hpp"
#include "../include/OrderParser.hpp"
#include "../include/Process.hpp"
#include "../include/Serialization.hpp"
#include <algorithm>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

Reception::Reception(double timeMultiplier, int cooksPerKitchen,
    int restockTime)
    : _timeMultiplier(timeMultiplier), _cooksPerKitchen(cooksPerKitchen),
      _restockTime(restockTime), _nextKitchenId(1)
{
}

Reception::~Reception()
{
    for (auto &kitchen : _kitchens) {
        if (kitchen && kitchen->process && kitchen->process->isAlive()) {
            if (kitchen->ipc) {
                try {
                    Message shutdownMsg(MessageType::SHUTDOWN);
                    kitchen->ipc->send(shutdownMsg.pack());
                } catch (...) {
                    // IPC might be broken, force kill
                }
            }
            kitchen->process->kill();
        }
    }
}

void Reception::run()
{
    std::cout << "PLAZZA Reception started!" << std::endl;
    std::cout << "Commands: <pizza_order> | status | exit" << std::endl;
    std::cout
        << "Order format: <type> <size> x<quantity>[; <type> <size> x<quantity>]*"
        << std::endl;
    std::cout << "Example: regina XXL x2; fantasia M x3" << std::endl;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty())
            continue;

        // Trim whitespace
        line.erase(0, line.find_first_not_of(" \t"));
        line.erase(line.find_last_not_of(" \t") + 1);

        if (line == "exit" || line == "quit") {
            break;
        }

        try {
            processCommand(line);
            updateKitchenLoad();// Update kitchen loads periodically
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }

        cleanupDeadKitchens();
    }

    std::cout << "Reception shutting down..." << std::endl;
}

void Reception::processCommand(const std::string &command)
{
    if (command == "status") {
        showStatus();
    } else {
        handleOrder(command);
    }
}

void Reception::handleOrder(const std::string &orderStr)
{
    try {
        auto orders = OrderParser::parseOrder(orderStr);
        auto pizzas = OrderParser::createPizzas(orders);

        if (pizzas.empty()) {
            std::cout << "No valid pizzas in order" << std::endl;
            return;
        }

        std::cout << "Order received: " << pizzas.size() << " pizza(s)"
                  << std::endl;
        distributePizzas(pizzas);

    } catch (const std::exception &e) {
        std::cerr << "Invalid order format: " << e.what() << std::endl;
        std::cerr << "Example: regina XXL x2; fantasia M x3" << std::endl;
    }
}

void Reception::showStatus()
{
    cleanupDeadKitchens();

    if (_kitchens.empty()) {
        std::cout << "No kitchens currently running" << std::endl;
        return;
    }

    std::cout << "\n=== KITCHEN STATUS ===" << std::endl;
    std::cout << "Number of active kitchens: " << _kitchens.size()
              << std::endl;

    for (auto &kitchen : _kitchens) {
        if (kitchen && kitchen->process && kitchen->process->isAlive()) {
            std::cout << "Kitchen " << kitchen->id << ": PID "
                      << kitchen->process->getPid()
                      << " - Load: " << kitchen->currentLoad << "/"
                      << (2 * _cooksPerKitchen) << std::endl;
        }
    }
    std::cout << "=====================\n" << std::endl;
}

void Reception::createKitchen()
{
    auto kitchenInfo = std::make_unique<KitchenInfo>(_nextKitchenId);
    kitchenInfo->process = std::make_unique<Process>();
    kitchenInfo->ipc = std::make_unique<IPC>();

    try {
        kitchenInfo->ipc->createPipe();
        pid_t pid = kitchenInfo->process->fork();

        if (pid == 0) {
            // Child process - run kitchen
            kitchenInfo->ipc->closeWrite();

            Kitchen kitchen(_nextKitchenId, _cooksPerKitchen, _timeMultiplier,
                _restockTime, std::move(kitchenInfo->ipc));
            kitchen.run();
            exit(0);
        } else {
            // Parent process - close read end, keep write end
            kitchenInfo->ipc->closeRead();

            _kitchens.push_back(std::move(kitchenInfo));
            std::cout << "Created kitchen " << _nextKitchenId << " with PID "
                      << pid << std::endl;
            _nextKitchenId++;
        }
    } catch (const std::exception &e) {
        std::cerr << "Failed to create kitchen: " << e.what() << std::endl;
    }
}

void Reception::distributePizzas(
    const std::vector<std::shared_ptr<Pizza>> &pizzas)
{
    for (auto &pizza : pizzas) {
        int bestKitchen = findBestKitchen();

        if (bestKitchen == -1) {
            // No available kitchen, create a new one
            createKitchen();
            bestKitchen = _kitchens.size() - 1;

            // Give time for the kitchen to start
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        if (sendPizzaToKitchen(bestKitchen, pizza)) {
            _kitchens[bestKitchen]->currentLoad++;
            std::cout << "Assigned " << pizza->getTypeName() << " "
                      << pizza->getSizeName() << " to kitchen "
                      << _kitchens[bestKitchen]->id << std::endl;
        } else {
            std::cerr << "Failed to send pizza to kitchen "
                      << _kitchens[bestKitchen]->id << std::endl;
            // Retry or create new kitchen
            createKitchen();
            if (sendPizzaToKitchen(_kitchens.size() - 1, pizza)) {
                _kitchens.back()->currentLoad++;
                std::cout << "Retried: Assigned " << pizza->getTypeName()
                          << " " << pizza->getSizeName() << " to kitchen "
                          << _kitchens.back()->id << std::endl;
            }
        }
    }
}

bool Reception::sendPizzaToKitchen(int kitchenIndex,
    std::shared_ptr<Pizza> pizza)
{
    if (kitchenIndex < 0
        || kitchenIndex >= static_cast<int>(_kitchens.size())) {
        return false;
    }

    auto &kitchen = _kitchens[kitchenIndex];
    if (!kitchen || !kitchen->ipc) {
        return false;
    }

    try {
        Message pizzaMsg(MessageType::PIZZA_ORDER, pizza->serialize());
        kitchen->ipc->send(pizzaMsg.pack());
        return true;
    } catch (const std::exception &e) {
        std::cerr << "IPC send failed: " << e.what() << std::endl;
        return false;
    }
}

int Reception::findBestKitchen() const
{
    if (_kitchens.empty()) {
        return -1;
    }

    int bestKitchen = -1;
    int minLoad = INT_MAX;

    for (size_t i = 0; i < _kitchens.size(); ++i) {
        auto &kitchen = _kitchens[i];
        if (kitchen && kitchen->process && kitchen->process->isAlive()) {
            // Check if kitchen can accept more pizzas
            if (kitchen->currentLoad < (2 * _cooksPerKitchen)
                && kitchen->currentLoad < minLoad) {
                minLoad = kitchen->currentLoad;
                bestKitchen = static_cast<int>(i);
            }
        }
    }

    return bestKitchen;
}

void Reception::updateKitchenLoad()
{
    // This would be called when receiving completion messages from kitchens
    // For now, we'll implement a simple periodic update
    static auto lastUpdate = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();

    if (std::chrono::duration_cast<std::chrono::seconds>(now - lastUpdate)
            .count()
        >= 2) {
        for (auto &kitchen : _kitchens) {
            if (kitchen && kitchen->currentLoad > 0) {
                kitchen->currentLoad = std::max(0, kitchen->currentLoad - 1);
            }
        }
        lastUpdate = now;
    }
}

void Reception::cleanupDeadKitchens()
{
    auto it = std::remove_if(_kitchens.begin(), _kitchens.end(),
        [](const std::unique_ptr<KitchenInfo> &kitchen) {
            return !kitchen || !kitchen->process
                || !kitchen->process->isAlive();
        });

    if (it != _kitchens.end()) {
        size_t removed = std::distance(it, _kitchens.end());
        _kitchens.erase(it, _kitchens.end());

        if (removed > 0) {
            std::cout << "Cleaned up " << removed << " inactive kitchen(s)"
                      << std::endl;
        }
    }
}
