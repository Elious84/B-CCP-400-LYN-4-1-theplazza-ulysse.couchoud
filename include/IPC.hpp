/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** IPC - Unix Domain Sockets version
*/

#ifndef IPC_HPP_
#define IPC_HPP_

#pragma once
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

class IPC {
public:
    IPC();
    ~IPC();

    void createSocket();
    void bindSocket(const std::string &path);
    void connectSocket(const std::string &path);
    int acceptConnection();

    void send(const std::string &message);
    std::string receive();

    void closeSocket();
    void setNonBlocking(bool nonBlocking = true);

    IPC &operator<<(const std::string &message);
    IPC &operator>>(std::string &message);

    int getSocketFd() const;
    bool isConnected() const;

private:
    int _sockfd;
    int _clientfd;
    std::string _socketPath;
    bool _isServer;
    bool _connected;
    struct sockaddr_un _addr;

    void cleanup();
    ssize_t sendAll(const void *data, size_t size);
    ssize_t receiveAll(void *data, size_t size);
};

#endif /* !IPC_HPP_ */
