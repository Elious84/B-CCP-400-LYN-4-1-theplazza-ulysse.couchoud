/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Kitchen
*/

#include "../include/Kitchen.hpp"
#include "../include/Serialization.hpp"
#include <iostream>
#include <thread>
#include <unistd.h>

Kitchen::Kitchen(int id, int numCooks, double timeMultiplier, int restockTime,
    std::unique_ptr<IPC> ipc)
    : _id(id), _numCooks(numCooks), _timeMultiplier(timeMultiplier),
      _restockTime(restockTime), _ipc(std::move(ipc)), _running(true),
      _lastActivity(std::chrono::steady_clock::now())
{
    _threadPool = std::make_unique<ThreadPool>(numCooks);

    for (int i = 0; i < numCooks; ++i) {
        _cooks.push_back(std::make_unique<Cook>(i, timeMultiplier, id));
    }

    initializeStock();
}

Kitchen::~Kitchen() = default;

void Kitchen::run()
{
    std::cout << "Kitchen " << _id << " started with PID " << getpid()
              << std::endl;

    std::thread ipcHandler(&Kitchen::handleIPC, this);
    std::thread restockThread(&Kitchen::restockIngredients, this);
    std::thread queueProcessor(&Kitchen::processPizzaQueue, this);
    std::thread inactivityChecker(&Kitchen::checkInactivity, this);

    // Wait for threads to finish
    if (ipcHandler.joinable())
        ipcHandler.join();
    if (restockThread.joinable())
        restockThread.join();
    if (queueProcessor.joinable())
        queueProcessor.join();
    if (inactivityChecker.joinable())
        inactivityChecker.join();

    std::cout << "Kitchen " << _id << " shutting down" << std::endl;
}

void Kitchen::handleIPC()
{
    while (_running) {
        try {
            std::string messageData = _ipc->receive();
            if (messageData.empty()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                continue;
            }

            Message msg;
            msg.unpack(messageData);

            switch (msg.getType()) {
                case MessageType::PIZZA_ORDER: {
                    auto pizza = std::make_shared<Pizza>(
                        Pizza::deserialize(msg.getPayload()));
                    addPizza(pizza);
                    std::cout << "Kitchen " << _id
                              << " received order: " << pizza->getTypeName()
                              << " " << pizza->getSizeName() << std::endl;
                    break;
                }
                case MessageType::SHUTDOWN:
                    std::cout << "Kitchen " << _id
                              << " received shutdown signal" << std::endl;
                    _running = false;
                    return;
                default:
                    break;
            }
        } catch (const std::exception &e) {
            // IPC might be broken or parent died
            std::cout << "Kitchen " << _id << " IPC error: " << e.what()
                      << std::endl;
            break;
        }
    }
}

void Kitchen::addPizza(std::shared_ptr<Pizza> pizza)
{
    {
        std::lock_guard<std::mutex> lock(_queueMutex);
        _pizzaQueue.push(pizza);
    }
    _lastActivity = std::chrono::steady_clock::now();
}

bool Kitchen::canAcceptOrder() const
{
    std::lock_guard<std::mutex> lock(_queueMutex);
    return _pizzaQueue.size() < static_cast<size_t>(2 * _numCooks);
}

size_t Kitchen::getCurrentLoad() const
{
    std::lock_guard<std::mutex> lock(_queueMutex);
    return _pizzaQueue.size() + _threadPool->getActiveThreads();
}

void Kitchen::initializeStock()
{
    std::lock_guard<std::mutex> lock(_stockMutex);

    _stock[Ingredient::Dough] = 5;
    _stock[Ingredient::Tomato] = 5;
    _stock[Ingredient::Gruyere] = 5;
    _stock[Ingredient::Ham] = 5;
    _stock[Ingredient::Mushrooms] = 5;
    _stock[Ingredient::Steak] = 5;
    _stock[Ingredient::Eggplant] = 5;
    _stock[Ingredient::GoatCheese] = 5;
    _stock[Ingredient::ChiefLove] = 5;
}

void Kitchen::restockIngredients()
{
    while (_running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(_restockTime));

        std::lock_guard<std::mutex> lock(_stockMutex);
        for (auto &[ingredient, quantity] : _stock) {
            quantity++;
        }
    }
}

bool Kitchen::hasIngredients(const Pizza &pizza) const
{
    std::lock_guard<std::mutex> lock(_stockMutex);

    for (const auto &ingredient : pizza.getIngredients()) {
        auto it = _stock.find(ingredient);
        if (it == _stock.end() || it->second <= 0) {
            return false;
        }
    }
    return true;
}

void Kitchen::consumeIngredients(const Pizza &pizza)
{
    std::lock_guard<std::mutex> lock(_stockMutex);

    for (const auto &ingredient : pizza.getIngredients()) {
        auto it = _stock.find(ingredient);
        if (it != _stock.end()) {
            it->second--;
        }
    }
}

void Kitchen::processPizzaQueue()
{
    while (_running) {
        std::shared_ptr<Pizza> pizza;

        {
            std::lock_guard<std::mutex> lock(_queueMutex);
            if (!_pizzaQueue.empty()) {
                pizza = _pizzaQueue.front();
                _pizzaQueue.pop();
            }
        }

        if (pizza && hasIngredients(*pizza)) {
            consumeIngredients(*pizza);

            _threadPool->enqueue([this, pizza]() {
                // Find available cook
                for (auto &cook : _cooks) {
                    if (!cook->isBusy()) {
                        cook->cookPizza(pizza);

                        // Update last activity AFTER cooking is done
                        _lastActivity = std::chrono::steady_clock::now();
                        break;
                    }
                }
            });

        } else if (pizza) {
            // Put pizza back in queue if no ingredients
            std::lock_guard<std::mutex> lock(_queueMutex);
            _pizzaQueue.push(pizza);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Kitchen::checkInactivity()
{
    while (_running) {
        auto now = std::chrono::steady_clock::now();
        auto timeSinceLastActivity =
            std::chrono::duration_cast<std::chrono::seconds>(
                now - _lastActivity);

        // Check if there's still work to do
        bool hasWork = false;
        {
            std::lock_guard<std::mutex> lock(_queueMutex);
            hasWork =
                !_pizzaQueue.empty() || _threadPool->getActiveThreads() > 0;
        }

        // Only close if no work AND inactive for 5 seconds
        if (!hasWork && timeSinceLastActivity.count() >= 5) {
            std::cout << "Kitchen " << _id << " closing due to inactivity"
                      << std::endl;
            _running = false;
            break;
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void Kitchen::displayStatus() const
{
    std::lock_guard<std::mutex> stockLock(_stockMutex);
    std::lock_guard<std::mutex> queueLock(_queueMutex);

    std::cout << "Kitchen " << _id << " Status:" << std::endl;
    std::cout << "  Active cooks: " << _threadPool->getActiveThreads() << "/"
              << _numCooks << std::endl;
    std::cout << "  Queue size: " << _pizzaQueue.size() << std::endl;
    std::cout << "  Stock:" << std::endl;

    for (const auto &[ingredient, quantity] : _stock) {
        std::cout << "    Ingredient " << static_cast<int>(ingredient) << ": "
                  << quantity << std::endl;
    }
}
