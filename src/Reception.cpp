/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Reception - Version avec réutilisation des IDs de cuisines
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
#include <set>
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
    // Fermer proprement toutes les cuisines
    for (auto &kitchen : _kitchens) {
        if (kitchen && kitchen->process && kitchen->process->isAlive()) {
            try {
                Message shutdownMsg(MessageType::SHUTDOWN, "");
                kitchen->ipc->send(shutdownMsg.pack());
            } catch (...) {
                // Ignorer les erreurs de communication
            }
            kitchen->process->kill();
        }
    }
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
    std::cout << "Example: regina XXL x2; fantasia M x3\n" << std::endl;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty())
            continue;

        line.erase(0, line.find_first_not_of(" \t"));
        line.erase(line.find_last_not_of(" \t") + 1);

        if (line.empty())
            continue;

        // Ignorer les commentaires C++
        if (line.length() >= 2 && line.substr(0, 2) == "//")
            continue;

        if (line == "exit" || line == "quit") {
            break;
        }

        try {
            // Nettoyer les cuisines fermées AVANT de traiter la commande
            cleanKitchen();
            processCommand(line);
            // Vérifier les messages de retour des cuisines
            checkKitchenMessages();
            // Nettoyer à nouveau après traitement
            cleanKitchen();
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }

    std::cout << "Reception shutting down..." << std::endl;
}

int Reception::getNextAvailableKitchenId()
{
    // Collecter les IDs actuellement utilisés
    std::set<int> usedIds;
    for (const auto &kitchen : _kitchens) {
        if (kitchen) {
            usedIds.insert(kitchen->id);
        }
    }

    // Trouver le plus petit ID disponible (en commençant par 1)
    for (int id = 1; id <= _nextKitchenId; ++id) {
        if (usedIds.find(id) == usedIds.end()) {
            std::cout << "Reusing kitchen ID " << id << std::endl;
            return id;
        }
    }

    // Si tous les IDs sont utilisés, créer un nouveau
    std::cout << "Creating new kitchen ID " << _nextKitchenId << std::endl;
    return _nextKitchenId++;
}

void Reception::createKitchen()
{
    // Utiliser toujours un nouvel ID pour éviter les conflits
    int kitchenId = _nextKitchenId++;

    auto kitchenInfo = std::make_unique<KitchenInfo>(kitchenId);
    kitchenInfo->process = std::make_unique<Process>();
    kitchenInfo->ipc = std::make_unique<IPC>();

    try {
        // Créer le socket path unique pour cette cuisine
        std::string socketPath =
            "/tmp/plazza_kitchen_" + std::to_string(kitchenId) + ".sock";

        // S'assurer que le socket n'existe pas déjà
        unlink(socketPath.c_str());

        kitchenInfo->ipc->createSocket();
        kitchenInfo->ipc->bindSocket(socketPath);
        kitchenInfo->ipc->setNonBlocking(true);

        pid_t pid = kitchenInfo->process->fork();

        if (pid == 0) {
            // Processus enfant - cuisine
            auto childIpc = std::make_unique<IPC>();
            childIpc->createSocket();
            childIpc->connectSocket(socketPath);

            Kitchen kitchen(kitchenId, _cooksPerKitchen, _timeMultiplier,
                _restockTime, std::move(childIpc));
            kitchen.run();
            exit(0);
        } else {
            // Processus parent - réception
            kitchenInfo->process->setPid(pid);

            // Attendre la connexion de la cuisine
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            if (kitchenInfo->ipc->acceptConnection() != -1) {
                _kitchens.push_back(std::move(kitchenInfo));
                std::cout << "Created kitchen " << kitchenId << " with PID "
                          << pid << std::endl;
            } else {
                std::cerr << "Failed to establish connection with kitchen "
                          << kitchenId << std::endl;
            }
        }
    } catch (const std::exception &e) {
        std::cerr << "Failed to create kitchen: " << e.what() << std::endl;
    }
}

void Reception::handleOrder(const std::string &orderStr)
{
    // Nettoyer d'abord les cuisines fermées
    cleanKitchen();

    try {
        auto orders = OrderParser::parseOrder(orderStr);
        auto pizzas = OrderParser::createPizzas(orders);

        if (pizzas.empty()) {
            std::cout << "No valid pizzas in order" << std::endl;
            return;
        }

        std::cout << "Reception: received " << pizzas.size() << " pizza(s)"
                  << std::endl;

        for (const auto &pizza : pizzas) {
            // Nettoyer avant chaque pizza pour s'assurer d'avoir des cuisines valides
            cleanKitchen();

            // Trouver la cuisine avec la charge la plus faible
            KitchenInfo *targetKitchen = findBestKitchen();

            if (!targetKitchen) {
                std::cout << "No available kitchen, creating new one..."
                          << std::endl;
                createKitchen();
                targetKitchen =
                    _kitchens.empty() ? nullptr : _kitchens.back().get();
            }

            if (targetKitchen) {
                targetKitchen->currentLoad++;
                try {
                    Message pizzaMsg(MessageType::PIZZA_ORDER, pizza->pack());
                    targetKitchen->ipc->send(pizzaMsg.pack());
                    std::cout << "Sent pizza " << pizza->getTypeName() << " "
                              << pizza->getSizeName() << " to kitchen "
                              << targetKitchen->id << std::endl;
                } catch (const std::exception &e) {
                    std::cerr << "IPC send failed to kitchen "
                              << targetKitchen->id << ": " << e.what()
                              << std::endl;
                    targetKitchen->currentLoad--;// Décrémenter en cas d'échec
                }
            } else {
                std::cerr << "Failed to find or create a kitchen for pizza"
                          << std::endl;
            }
        }

    } catch (const std::exception &e) {
        std::cerr << "Invalid order format: " << e.what() << std::endl;
        std::cerr << "Example: regina XXL x2; fantasia M x3" << std::endl;
    }
}

KitchenInfo *Reception::findBestKitchen()
{
    KitchenInfo *bestKitchen = nullptr;
    int minLoad = INT_MAX;

    for (auto &kitchen : _kitchens) {
        if (kitchen && kitchen->process && kitchen->process->isAlive()) {
            int maxCapacity = _cooksPerKitchen * 2;

            if (kitchen->currentLoad < maxCapacity
                && kitchen->currentLoad < minLoad) {
                minLoad = kitchen->currentLoad;
                bestKitchen = kitchen.get();
            }
        }
    }

    return bestKitchen;
}

void Reception::checkKitchenMessages()
{
    for (auto &kitchen : _kitchens) {
        if (kitchen && kitchen->ipc && kitchen->process
            && kitchen->process->isAlive()) {
            try {
                std::string messageData = kitchen->ipc->receive();
                if (!messageData.empty()) {
                    Message msg;
                    msg.unpack(messageData);

                    if (msg.getType() == MessageType::PIZZA_READY) {
                        std::cout << "[RECEPTION] " << msg.getPayload()
                                  << std::endl;
                        // Décrémenter la charge de la cuisine
                        if (kitchen->currentLoad > 0) {
                            kitchen->currentLoad--;
                        }
                    }
                }
            } catch (const std::exception &e) {
                // Ignorer les erreurs de lecture non-bloquante
            }
        }
    }
}

void Reception::cleanKitchen()
{
    pid_t exited_pid;
    int status;

    while ((exited_pid = waitpid(-1, &status, WNOHANG)) > 0) {
        std::cout << "Reception: Kitchen process with PID " << exited_pid
                  << " has finished." << std::endl;
    }

    auto it = std::remove_if(_kitchens.begin(), _kitchens.end(),
        [](const std::unique_ptr<KitchenInfo> &kitchen) {
            if (!kitchen || !kitchen->process) {
                return true;
            }

            bool isAlive = kitchen->process->isAlive();
            if (!isAlive) {
                std::cout << "Reception: Removing dead kitchen " << kitchen->id
                          << " (PID: " << kitchen->process->getPid() << ")"
                          << std::endl;
            }
            return !isAlive;
        });

    if (it != _kitchens.end()) {
        size_t removedCount = std::distance(it, _kitchens.end());
        _kitchens.erase(it, _kitchens.end());
        std::cout << "Reception: Cleaned up " << removedCount
                  << " dead kitchen(s)" << std::endl;
    }
}

void Reception::showStatus()
{
    cleanKitchen();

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
                      << (2 * _cooksPerKitchen) << " ("
                      << (kitchen->currentLoad * 100 / (2 * _cooksPerKitchen))
                      << "%)" << std::endl;

            try {
                Message statusRequest(MessageType::STATUS_REQUEST, "");
                kitchen->ipc->send(statusRequest.pack());
            } catch (const std::exception &e) {
                std::cout << "  [Warning] Cannot get detailed status: "
                          << e.what() << std::endl;
            }
        }
    }
    std::cout << "=====================\n" << std::endl;
}
