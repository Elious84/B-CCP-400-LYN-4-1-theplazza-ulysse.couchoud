/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Cook - Version corrigée
*/

#include "../include/Cook.hpp"
#include "../include/IPC.hpp"
#include "../include/Serialization.hpp"

#include <iostream>
#include <mutex>
#include <thread>

Cook::Cook(int id, double timeMultiplier, int kitchenId)
    : _id(id), _kitchenId(kitchenId), _timeMultiplier(timeMultiplier),
      _isBusy(false)
{
}

bool Cook::checkIngredient(std::shared_ptr<Pizza> pizza,
    std::map<Ingredient, int> &stock, std::mutex &stockMutex)
{
    std::lock_guard<std::mutex> lock(stockMutex);

    // D'abord vérifier si on a tous les ingrédients nécessaires
    for (const auto &ingredient : pizza->getIngredients()) {
        if (stock[ingredient] <= 0) {
            return false;
        }
    }

    // Si on a tout, consommer les ingrédients
    for (const auto &ingredient : pizza->getIngredients()) {
        stock[ingredient]--;
    }

    return true;
}

bool Cook::isBusy() const
{
    return _isBusy;
}

int Cook::getId() const
{
    return _id;
}

void Cook::cookPizza(std::shared_ptr<Pizza> pizza, IPC &ipc,
    std::map<Ingredient, int> &stock, std::mutex &stockMutex)
{
    _isBusy = true;

    // Attendre d'avoir les ingrédients avec une limite de tentatives
    int attempts = 0;
    const int maxAttempts = 100;// Éviter la boucle infinie

    while (
        !checkIngredient(pizza, stock, stockMutex) && attempts < maxAttempts) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        attempts++;
    }

    if (attempts >= maxAttempts) {
        std::cerr << "Cook " << _id << " couldn't get ingredients for "
                  << pizza->getTypeName() << " " << pizza->getSizeName()
                  << std::endl;
        _isBusy = false;
        return;
    }

    std::cout << "Kitchen " << _kitchenId << ": Cook " << _id
              << " started cooking " << pizza->getTypeName() << " "
              << pizza->getSizeName() << std::endl;

    // Simuler la cuisson avec le multiplicateur de temps
    auto cookingTime = std::chrono::milliseconds(static_cast<long long>(
        pizza->getCookingTime().count() * _timeMultiplier));
    std::this_thread::sleep_for(cookingTime);

    std::cout << "Kitchen " << _kitchenId << ": Cook " << _id
              << " finished cooking " << pizza->getTypeName() << " "
              << pizza->getSizeName() << std::endl;

    // Envoyer un message à la réception que la pizza est prête
    try {
        Message readyMsg(MessageType::PIZZA_READY,
            "Pizza ready: " + pizza->getTypeName() + " "
                + pizza->getSizeName());
        ipc.send(readyMsg.pack());
        std::cout << "[RECEPTION]: Order ready: " << pizza->getTypeName()
                  << " " << pizza->getSizeName() << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Failed to send ready message: " << e.what() << std::endl;
    }

    _isBusy = false;
}
