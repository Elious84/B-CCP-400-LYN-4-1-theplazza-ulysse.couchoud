/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Process
*/

#ifndef PROCESS_HPP_
#define PROCESS_HPP_

#pragma once
#include <unistd.h>
#include <sys/wait.h>
#include <memory>

class Process {
    public:
        Process();
        ~Process();

        pid_t fork();
        void wait();
        void kill(int signal = SIGTERM);
        bool isAlive() const;
        pid_t getPid() const { return _pid; }
        void setPid(pid_t pid);

    private:
        pid_t _pid;
        bool _isParent;
};

#endif /* !PROCESS_HPP_ */
