/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** IPC
*/

#include "../../include/ipc/IPC.hpp"
#include <fcntl.h>
#include <unistd.h>

IPC::IPC(const std::string path, bool isWriter)
{
    this->_path = path;
    this->_isWriter = isWriter;

    mkfifo(_path.c_str(), 0666);
    
    isWriter ? this->_fd = open(_path.c_str(), O_WRONLY) : this->_fd = open(_path.c_str(), O_RDONLY);
    if (this->_fd == -1){
        throw IPC::Error("Can not open the file: " + _path);
    }
    std::cout << "FIFO successfully opened: " << _path 
              << (isWriter ? " (Write mode)" : " (Read mode)") << std::endl;
}

IPC::~IPC()
{
    this->close();
    ::unlink(_path.c_str());
}

bool IPC::send(std::string msg)
{
    if (msg.length() > 256)
        throw IPC::Error("Message is too long");
    if (write(_fd, msg.c_str(), msg.length()) < 0)
        throw IPC::Error("Can not write '" + msg + "' on the file");
    std::cout << "Correctly send the message\n";
    return true;
}

void IPC::close()
{
    ::close(this->_fd);
}

std::string IPC::receive()
{
    char buffer[256];

    ssize_t bytesRead = read(_fd, buffer, sizeof(buffer) - 1);
    if (bytesRead > 0) {
        buffer[bytesRead] = '\0';
        return std::string(buffer);
    }
    return "";
}

IPC::Error::Error(std::string errorMsg) : _errorMsg(errorMsg) 
{
}

const char *IPC::Error::what() const noexcept {
    return _errorMsg.c_str();
}
