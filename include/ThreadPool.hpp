/*
** EPITECH PROJECT, 2024
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** ThreadPool.hpp
*/
#include <vector>
#include <thread>
#include <mutex>

#ifndef THREAD_POOL_HPP
    #define THREAD_POOL_HPP
/**
 * @class ThreadPool
 * @brief A simple thread pool implementation for managing multiple threads
 * 
 * This class provides basic functionality to create, manage, and synchronize
 * multiple threads. It allows adding threads with arbitrary functions and
 * arguments, removing threads, and releasing all threads.
 */
class ThreadPool {
    private:
        /** @brief Vector containing all threads managed by the pool */
        std::vector<std::thread> _threads;
        
        /** @brief Mutex for thread-safe operations on the thread pool */
        std::mutex _mutex;
    public:
        /** 
         * @brief Default constructor 
         */
        ThreadPool() = default;
        
        /**
         * @brief Default destructor
         */
        ~ThreadPool() = default;

        /**
         * @brief Adds a new thread to the pool with the specified function and arguments
         * 
         * @tparam Func The type of the function to execute in the thread
         * @tparam Args The types of the arguments to pass to the function
         * @param function The function to be executed in the new thread
         * @param args The arguments to pass to the function
         * 
         * @note This method is thread-safe, protected by a mutex
         */
        template<typename Func, typename ...Args>
        void add(Func &&function, Args &&...args) {
            std::lock_guard<std::mutex> lock(_mutex);
            this->_threads.emplace_back(std::forward<Func>(function), std::forward<Args>(args)...);
        }

        /**
         * @brief Removes a thread at the specified position
         * 
         * @param pos The position of the thread to remove
         * 
         * @note This method is expected to be thread-safe
         */
        void remove(size_t pos);
        
        /**
         * @brief Releases all threads in the pool
         * 
         * @note This method is expected to wait for all threads to finish
         * execution before destroying them
         */
        void release();
};
#endif