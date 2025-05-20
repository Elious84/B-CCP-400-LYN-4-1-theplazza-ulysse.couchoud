/*
** EPITECH PROJECT, 2024
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** ThreadPool.cpp
*/

#include "ThreadPool.hpp"


void ThreadPool::remove(size_t pos) {
    this->_threads[pos].join();
    this->_threads.erase(this->_threads.begin() + pos);
}

void ThreadPool::release() {
    for (auto &thread : this->_threads)
        thread.join();
    this->_threads.clear();
}