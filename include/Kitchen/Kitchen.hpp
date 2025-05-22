/*
** EPITECH PROJECT, 2024
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Kitchen.hpp
*/
#include <memory>
#include "reception/reception.hpp"
#include "Kitchen/Storage.hpp"
#include "pizza/IPizza.hpp"

#ifndef KITCHEN_HPP
    #define KITCHEN_HPP
    #define NOW std::chrono::system_clock::now()
    #define UPDATE_TIME NOW + std::chrono::seconds(5);

typedef std::chrono::system_clock::time_point time_t;

/**
 * @class Kitchen
 * @brief Class that manages kitchen operations for pizza preparation
 * 
 * The Kitchen class handles the preparation of pizzas using threads.
 * It manages cooks and coordinates with the storage and reception.
 */
class Kitchen {
    public:
        /**
         * @brief Main kitchen thread function
         * 
         * This function manages the kitchen operations, handling pizza orders
         * and allocating cooks to prepare them.
         * 
         * @param is_open Shared pointer to a boolean indicating if the kitchen is open
         * @param reception Reference to the Reception handling orders
         * @param storage Shared pointer to the Storage containing ingredients
         */
        static void threadKitchen(std::shared_ptr<bool> is_open, Reception &reception, std::shared_ptr<Storage> storage);
        
        /**
         * @brief Function for cooking a specific pizza
         * 
         * This function is executed by a cook thread to prepare a pizza. It checks
         * ingredient availability, prepares the pizza, and updates its status.
         * 
         * @param is_open Shared pointer to a boolean indicating if the cook is busy
         * @param reception Reference to the Reception handling orders
         * @param storage Shared pointer to the Storage containing ingredients
         * @param pizza Shared pointer to the Pizza to be prepared
         */
        static void threadCook(std::shared_ptr<bool> is_open, Reception &reception, std::shared_ptr<Storage> storage, std::shared_ptr<IPizza> pizza);

        /**
         * @brief Thread function for periodically replenishing ingredients
         * 
         * This function runs in a separate thread and periodically adds ingredients
         * to all storage instances when they fall below a threshold level. It uses
         * the regeneration time from reception to determine update frequency.
         * 
         * @param storages Vector of shared pointers to Storage instances
         * @param storage_mutex Mutex for thread-safe access to the storage vector
         * @param reception Reference to the Reception providing regeneration timing
         */
        static void updateIngredient(std::vector<std::shared_ptr<Storage>> &storages, std::mutex &storage_mutex, Reception &reception);
        /**
         * @brief Function for safely terminating kitchen operations
         * 
         * This function handles the shutdown process for a kitchen, ensuring all resources
         * are properly cleaned up. It stops all running cook threads, closes storage access,
         * and signals to the reception that the kitchen is no longer operational.
         * 
         * @param storages Vector of shared pointers to Storage instances to be cleaned up
         * @param storage_mutex Mutex for thread-safe access to the storage vector
         * @param reception Reference to the Reception to update kitchen status
         * @param cooks ThreadPool of cook threads that need to be terminated
         * @param is_opens Vector of shared pointers to booleans controlling thread execution
         */
        static void terminateKitchen(std::vector<std::shared_ptr<Storage>> &storages, std::mutex &storage_mutex, Reception &reception, ThreadPool &cooks, std::vector<std::shared_ptr<bool>> &is_opens);
};
#endif