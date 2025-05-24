/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Process
*/

#include "../include/Process.hpp"
#include <signal.h>
#include <stdexcept>

Process::Process() : _pid(-1), _isParent(true)
{
}

Process::~Process()
{
    if (_isParent && _pid > 0 && isAlive()) {
        kill();
        wait();
    }
}

pid_t Process::fork()
{
    _pid = ::fork();

    if (_pid == -1) {
        throw std::runtime_error("Fork failed");
    }

    if (_pid == 0) {
        _isParent = false;
    }

    return _pid;
}

void Process::wait()
{
    if (_pid > 0 && _isParent) {
        int status;
        waitpid(_pid, &status, 0);
    }
}

void Process::kill(int signal)
{
    if (_pid > 0 && _isParent) {
        ::kill(_pid, signal);
    }
}

bool Process::isAlive() const
{
    if (_pid <= 0)
        return false;

    int status;
    pid_t result = waitpid(_pid, &status, WNOHANG);
    return result == 0;
}

void Process::setPid(pid_t pid)
{
    this->_pid = pid;
}