/*
** EPITECH PROJECT, 2024
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** DataBase.hpp
*/
#include <atomic>
#include <mutex>
#include <vector>
#include <array>
#include "pizza/IPizza.hpp"
#include "reception/reception.hpp"

#ifndef STORAGE_HPP
    #define STORAGE_HPP

/**
 * @class Storage
 * @brief Manages kitchen inventory for pizzas and ingredients
 *
 * The Storage class provides thread-safe access to pizza and ingredient storage.
 * It manages a collection of prepared pizzas and keeps track of available ingredients.
 * All operations are protected by mutex to ensure thread safety in concurrent environments.
 */
class Storage {
    private:
        /**
         * @brief Counter for the number of items in storage
         */
        std::atomic<int> _contains{};

        /**
         * @brief Mutex for thread-safe access to storage
         */
        mutable std::mutex _mutex{};
        bool _is_lock = false;

        /**
         * @brief Collection of prepared pizzas
         */
        std::vector<std::shared_ptr<IPizza>> _pizzas;

        /**
         * @brief Inventory of ingredients with their quantities
         * 
         * Array of 9 ingredients, each initialized with 5 units
         */
        std::array<std::atomic<int>, 9> _ingredients{5, 5, 5, 5, 5, 5, 5, 5, 5};

    public:
        /**
         * @brief Retrieves and removes a pizza from storage
         * 
         * @return std::shared_ptr<IPizza> Pointer to the removed pizza, or nullptr if storage is empty
         * @note Thread-safe operation protected by mutex
         */
        std::shared_ptr<IPizza> popPizza();

        /**
         * @brief Adds a pizza to storage
         * 
         * @param pizza Shared pointer to the pizza to be added
         * @note Thread-safe operation protected by mutex
         */
        void pushPizza(std::shared_ptr<IPizza> pizza);

        /**
         * @brief Adds one unit of the specified ingredient to storage
         * 
         * @param ingredient The ingredient type to add
         * @note Thread-safe operation using atomic operations
         */
        void addIngredient(Ingredient ingredient);

        /**
         * @brief Attempts to remove one unit of the specified ingredient
         * 
         * @param ingredient The ingredient type to remove
         * @return true If the ingredient was successfully removed
         * @return false If there was insufficient quantity of the ingredient
         * @note Thread-safe operation using atomic operations
         */
        bool removeIngredient(Ingredient ingredient);

        void toggleLock();
        bool ingredientAvailable(std::vector<Ingredient> ingredient) const;
        std::array<std::atomic<int>, 9> &getIngredients();
};
#endif