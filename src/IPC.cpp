/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** IPC
*/

#include "../include/IPC.hpp"
#include <cstring>
#include <stdexcept>
#include <fcntl.h>

IPC::IPC() : _readFd(-1), _writeFd(-1), _pipeCreated(false)
{
}

IPC::~IPC()
{
    closeRead();
    closeWrite();
}

void IPC::createPipe()
{
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        throw std::runtime_error("Failed to create pipe");
    }

    _readFd = pipefd[0];
    _writeFd = pipefd[1];
    _pipeCreated = true;
    fcntl(_readFd, F_SETFL, O_NONBLOCK);
}

void IPC::send(const std::string &message)
{
    if (_writeFd == -1) {
        throw std::runtime_error("Write end of pipe not available");
    }

    size_t length = message.length();
    write(_writeFd, &length, sizeof(length));
    write(_writeFd, message.c_str(), length);
}

std::string IPC::receive()
{
    if (_readFd == -1) {
        throw std::runtime_error("Read end of pipe not available");
    }

    size_t length;
    ssize_t bytesRead = read(_readFd, &length, sizeof(length));
    if (bytesRead == -1 && errno == EAGAIN) {
        return "";
    }
    if (bytesRead <= 0) {
        return "";
    }

    std::string message(length, '\0');
    read(_readFd, &message[0], length);
    return message;
}

void IPC::closeWrite()
{
    if (_writeFd != -1) {
        close(_writeFd);
        _writeFd = -1;
    }
}

void IPC::closeRead()
{
    if (_readFd != -1) {
        close(_readFd);
        _readFd = -1;
    }
}

IPC &IPC::operator<<(const std::string &message)
{
    send(message);
    return *this;
}

IPC &IPC::operator>>(std::string &message)
{
    message = receive();
    return *this;
}
