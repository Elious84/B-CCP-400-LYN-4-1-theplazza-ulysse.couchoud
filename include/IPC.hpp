/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** IPC
*/

#ifndef IPC_HPP_
#define IPC_HPP_

#pragma once
#include <string>
#include <unistd.h>

class IPC {
    public:
        IPC();
        ~IPC();

        void createPipe();
        void send(const std::string &message);
        std::string receive();
        void closeWrite();
        void closeRead();

        // Operator overloads
        IPC &operator<<(const std::string &message);
        IPC &operator>>(std::string &message);

    private:
        int _readFd;
        int _writeFd;
        bool _pipeCreated;
    };
#endif /* !IPC_HPP_ */
