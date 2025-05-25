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
}

KitchenInfo::KitchenInfo(int kitchenId) : id(kitchenId), currentLoad(0)
{
}

KitchenInfo::~KitchenInfo()
{
}

void Reception::processCommand(const std::string &command)
{
    if (command == "status") {
        showStatus();
    } else {
        handleOrder(command);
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

        line.erase(0, line.find_first_not_of(" \t"));
        line.erase(line.find_last_not_of(" \t") + 1);

        if (line == "exit" || line == "quit") {
            break;
        }

        try {
            processCommand(line);
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }

    std::cout << "Reception shutting down..." << std::endl;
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

            kitchenInfo->process->setPid(pid);

            _kitchens.push_back(std::move(kitchenInfo));
            std::cout << "Created kitchen " << _nextKitchenId << " with PID "
                      << pid << std::endl;
            _nextKitchenId++;
        }
    } catch (const std::exception &e) {
        std::cerr << "Failed to create kitchen: " << e.what() << std::endl;
    }
}

void Reception::handleOrder(const std::string &orderStr)
{
    this->cleanKitchen();
    try {
        auto orders = OrderParser::parseOrder(orderStr);
        auto pizzas = OrderParser::createPizzas(orders);

        if (pizzas.empty()) {
            std::cout << "No valid pizzas in order" << std::endl;
            return;
        }

        std::cout << "Order received: " << pizzas.size() << " pizza(s)" << std::endl;

        for (const auto& pizza : pizzas) {
            this->cleanKitchen();
            KitchenInfo *targetKitchen = nullptr;

            // Find existing kitchen
            for (auto &kitchenPtr : _kitchens) {
                if (kitchenPtr->process->isAlive() && 
                    kitchenPtr->currentLoad < (_cooksPerKitchen * 2)) {
                    targetKitchen = kitchenPtr.get();
                    std::cout << "Found existing Kitchen " << targetKitchen->id << " with capacity." << std::endl;
                    break;
                }
            }

            // If no kitchen, create a new one
            if (!targetKitchen) {
                createKitchen();
                targetKitchen = _kitchens.back().get();
                std::cout << "Assigning to newly created Kitchen " << targetKitchen->id << "." << std::endl;
            }

            // Assign pizza to the avaible kitchen
            if (targetKitchen) {
                targetKitchen->currentLoad++;
                try {
                    Message pizzaMsg(MessageType::PIZZA_ORDER, pizza->serialize());
                    targetKitchen->ipc->send(pizzaMsg.pack());
                    std::cout << "Assigning 1 pizza to Kitchen " << targetKitchen->id << "." << std::endl;
                } catch (const std::exception &e) {
                    std::cerr << "IPC send failed for Kitchen " << targetKitchen->id << ": " << e.what() << ". Assuming it's dead." << std::endl;
                    targetKitchen->currentLoad--; // Annule l'augmentation de charge
                    // *** La cuisine est considérée comme morte - La supprimer IMMÉDIATEMENT ***
                    pid_t dead_pid = targetKitchen->process->getPid();
                    auto it = std::remove_if(_kitchens.begin(), _kitchens.end(),
                                             [dead_pid](const std::unique_ptr<KitchenInfo>& ki_ptr) {
                                                 return ki_ptr && ki_ptr->process && ki_ptr->process->getPid() == dead_pid;
                                             });
                    if (it != _kitchens.end()) {
                         _kitchens.erase(it, _kitchens.end());
                         std::cout << "Reception: Removed Kitchen " << targetKitchen->id << " (PID " << dead_pid << ") due to IPC failure." << std::endl;
                    }
                }
            }
        }

    } catch (const std::exception &e) {
        std::cerr << "Invalid order format: " << e.what() << std::endl;
        std::cerr << "Example: regina XXL x2; fantasia M x3" << std::endl;
    }
}

void Reception::cleanKitchen()
{
    pid_t exited_pid;
    int status;

    while ((exited_pid = waitpid(-1, &status, WNOHANG)) > 0) {
        std::cout << "Reception: Kitchen process with PID " << exited_pid << " has finished." << std::endl;

        auto it = std::remove_if(_kitchens.begin(), _kitchens.end(),
                                 [exited_pid](const std::unique_ptr<KitchenInfo>& ki_ptr) {
                                     return ki_ptr && ki_ptr->process && ki_ptr->process->getPid() == exited_pid;
                                 });

        if (it != _kitchens.end()) {
            _kitchens.erase(it, _kitchens.end());
            std::cout << "Reception: Removed KitchenInfo for PID " << exited_pid << " from list." << std::endl;
        } else {
            std::cout << "Reception: KitchenInfo for PID " << exited_pid 
                      << " was reaped but not found in the active list (already removed or never added properly?)." << std::endl;
        }
    }
}

void Reception::showStatus()
{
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
