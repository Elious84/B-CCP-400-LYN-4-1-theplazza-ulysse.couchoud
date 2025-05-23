/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** ThreadPool
*/

#ifndef THREADPOOL_HPP_
#define THREADPOOL_HPP_

#pragma once
#include <atomic>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

class ThreadPool {
public:
    explicit ThreadPool(size_t numThreads);
    ~ThreadPool();

    template<typename F> void enqueue(F &&f)
    {
        {
            std::lock_guard<std::mutex> lock(_queueMutex);
            if (_stop)
                return;
            _tasks.emplace(std::forward<F>(f));
        }
        _condition.notify_one();
    }

    void stop();
    size_t getActiveThreads() const
    {
        return _activeThreads;
    }
    size_t getQueueSize() const;

private:
    std::vector<std::thread> _workers;
    std::queue<std::function<void()>> _tasks;

    mutable std::mutex _queueMutex;
    std::condition_variable _condition;
    std::atomic<bool> _stop;
    std::atomic<size_t> _activeThreads;

    void worker();
};

#endif /* !THREADPOOL_HPP_ */
