/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** ThreadPool
*/

#include "../include/ThreadPool.hpp"

ThreadPool::ThreadPool(size_t numThreads) : _stop(false), _activeThreads(0)
{
    for (size_t i = 0; i < numThreads; ++i) {
        _workers.emplace_back(&ThreadPool::worker, this);
    }
}

ThreadPool::~ThreadPool()
{
    stop();
}

void ThreadPool::stop()
{
    {
        std::lock_guard<std::mutex> lock(_queueMutex);
        _stop = true;
    }

    _condition.notify_all();

    for (auto &worker : _workers) {
        if (worker.joinable()) {
            worker.join();
        }
    }
}

size_t ThreadPool::getQueueSize() const
{
    std::lock_guard<std::mutex> lock(_queueMutex);
    return _tasks.size();
}

void ThreadPool::worker()
{
    while (true) {
        std::function<void()> task;

        {
            std::unique_lock<std::mutex> lock(_queueMutex);
            _condition.wait(lock, [this] { return _stop || !_tasks.empty(); });

            if (_stop && _tasks.empty())
                return;

            task = std::move(_tasks.front());
            _tasks.pop();
        }

        _activeThreads++;
        task();
        _activeThreads--;
    }
}

// // Explicit template instantiation
// template void ThreadPool::enqueue<std::function<void()> &>(
//     std::function<void()> &);
// template void ThreadPool::enqueue<std::function<void()>>(
//     std::function<void()>);
