/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** IPC - Unix Domain Sockets implementation
*/

#include "../include/IPC.hpp"
#include <cstring>
#include <errno.h>
#include <fcntl.h>
#include <cstdint>
#include <iostream>
#include <stdexcept>

IPC::IPC() : _sockfd(-1), _clientfd(-1), _isServer(false), _connected(false)
{
    memset(&_addr, 0, sizeof(_addr));
}

IPC::~IPC()
{
    cleanup();
}

void IPC::createSocket()
{
    _sockfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (_sockfd == -1) {
        throw std::runtime_error("Failed to create Unix domain socket: "
            + std::string(strerror(errno)));
    }
}

void IPC::bindSocket(const std::string &path)
{
    if (_sockfd == -1) {
        createSocket();
    }

    _socketPath = path;
    _isServer = true;

    unlink(path.c_str());

    _addr.sun_family = AF_UNIX;
    strncpy(_addr.sun_path, path.c_str(), sizeof(_addr.sun_path) - 1);

    if (bind(_sockfd, reinterpret_cast<struct sockaddr *>(&_addr),
            sizeof(_addr))
        == -1) {
        throw std::runtime_error(
            "Failed to bind socket: " + std::string(strerror(errno)));
    }

    if (listen(_sockfd, 5) == -1) {
        throw std::runtime_error(
            "Failed to listen on socket: " + std::string(strerror(errno)));
    }

    std::cout << "Server listening on socket: " << path << std::endl;
}

void IPC::connectSocket(const std::string &path)
{
    if (_sockfd == -1) {
        createSocket();
    }

    _socketPath = path;
    _isServer = false;

    _addr.sun_family = AF_UNIX;
    strncpy(_addr.sun_path, path.c_str(), sizeof(_addr.sun_path) - 1);

    if (connect(_sockfd, reinterpret_cast<struct sockaddr *>(&_addr),
            sizeof(_addr))
        == -1) {
        throw std::runtime_error(
            "Failed to connect to socket: " + std::string(strerror(errno)));
    }

    _connected = true;
    std::cout << "Connected to socket: " << path << std::endl;
}

int IPC::acceptConnection()
{
    if (!_isServer || _sockfd == -1) {
        throw std::runtime_error("Cannot accept on non-server socket");
    }

    struct sockaddr_un clientAddr;
    socklen_t clientLen = sizeof(clientAddr);

    _clientfd = accept(_sockfd,
        reinterpret_cast<struct sockaddr *>(&clientAddr), &clientLen);
    if (_clientfd == -1) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            return -1;
        }
        throw std::runtime_error(
            "Failed to accept connection: " + std::string(strerror(errno)));
    }

    _connected = true;
    return _clientfd;
}

void IPC::setNonBlocking(bool nonBlocking)
{
    int fd = _isServer ? _sockfd : (_clientfd != -1 ? _clientfd : _sockfd);
    if (fd == -1)
        return;

    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1)
        return;

    if (nonBlocking) {
        flags |= O_NONBLOCK;
    } else {
        flags &= ~O_NONBLOCK;
    }

    fcntl(fd, F_SETFL, flags);
}

ssize_t IPC::sendAll(const void *data, size_t size)
{
    const char *ptr = static_cast<const char *>(data);
    size_t totalSent = 0;

    while (totalSent < size) {
        ssize_t sent = ::send(_isServer ? _clientfd : _sockfd, ptr + totalSent,
            size - totalSent, MSG_NOSIGNAL);
        if (sent == -1) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                continue;
            }
            return -1;
        }
        totalSent += sent;
    }
    return totalSent;
}

ssize_t IPC::receiveAll(void *data, size_t size)
{
    char *ptr = static_cast<char *>(data);
    size_t totalReceived = 0;

    while (totalReceived < size) {
        ssize_t received = recv(_isServer ? _clientfd : _sockfd,
            ptr + totalReceived, size - totalReceived, 0);
        if (received == -1) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                return totalReceived;
            }
            return -1;
        }
        if (received == 0) {
            return totalReceived;
        }
        totalReceived += received;
    }
    return totalReceived;
}

void IPC::send(const std::string &message)
{
    if (!_connected) {
        throw std::runtime_error("Socket not connected");
    }

    uint32_t length = message.length();

    if (sendAll(&length, sizeof(length)) != sizeof(length)) {
        throw std::runtime_error(
            "Failed to send message length: " + std::string(strerror(errno)));
    }

    if (sendAll(message.c_str(), length) != static_cast<ssize_t>(length)) {
        throw std::runtime_error(
            "Failed to send message: " + std::string(strerror(errno)));
    }
}

std::string IPC::receive()
{
    if (!_connected) {
        throw std::runtime_error("Socket not connected");
    }
    uint32_t length;
    ssize_t received = receiveAll(&length, sizeof(length));
    if (received <= 0) {
        if (received == 0 || errno == EAGAIN || errno == EWOULDBLOCK) {
            return "";
        }
        throw std::runtime_error("Failed to receive message length: "
            + std::string(strerror(errno)));
    }
    if (received != sizeof(length)) {
        return "";
    }
    if (length > 1024 * 1024) {
        throw std::runtime_error(
            "Message too large: " + std::to_string(length));
    }
    std::string message(length, '\0');
    received = receiveAll(&message[0], length);
    if (received != static_cast<ssize_t>(length)) {
        return "";
    }

    return message;
}

int IPC::getSocketFd() const
{
    return _sockfd;
}

bool IPC::isConnected() const
{
    return _connected;
}

void IPC::closeSocket()
{
    cleanup();
}

void IPC::cleanup()
{
    if (_clientfd != -1) {
        close(_clientfd);
        _clientfd = -1;
    }

    if (_sockfd != -1) {
        close(_sockfd);
        _sockfd = -1;
    }

    if (_isServer && !_socketPath.empty()) {
        unlink(_socketPath.c_str());
    }

    _connected = false;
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
