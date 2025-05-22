/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Process
*/

#include "../include/Process.hpp"
#include <iostream>
#include <signal.h>
#include <stdexcept>
#include <sys/wait.h>
#include <unistd.h>

Process::Process(const std::string &name)
    : _pid(getpid()), _isChild(false), _name(name)
{
}

Process::~Process()
{
}

Process::Process(Process &&other)
    : _pid(other._pid), _isChild(other._isChild), _name(std::move(other._name))
{
    // Réinitialiser l'autre processus
    other._pid = -1;
    other._isChild = false;
}

Process &Process::operator=(Process &&other)
{
    if (this != &other) {
        _pid = other._pid;
        _isChild = other._isChild;
        _name = std::move(other._name);

        // Réinitialiser l'autre processus
        other._pid = -1;
        other._isChild = false;
    }
    return *this;
}

pid_t Process::fork(std::function<int()> childFunction)
{
    pid_t pid = ::fork();

    if (pid < 0) {
        // Erreur
        throw std::runtime_error("Fork failed");
    } else if (pid == 0) {
        // Processus enfant
        _isChild = true;
        _pid = getpid();

        // Exécuter la fonction de l'enfant et sortir
        exit(childFunction());
    } else {
        // Processus parent
        _pid = pid;
        _isChild = false;
    }

    return pid;
}

void Process::waitForChild()
{
    if (_isChild) {
        throw std::runtime_error("Child process cannot wait for itself");
    }

    int status;
    pid_t result = waitpid(_pid, &status, 0);

    if (result < 0) {
        throw std::runtime_error("Wait for child failed");
    }
}

void Process::kill(int signal)
{
    if (_isChild) {
        throw std::runtime_error("Child process cannot kill itself this way");
    }

    if (::kill(_pid, signal) < 0) {
        throw std::runtime_error("Kill failed");
    }
}

pid_t Process::getCurrentPid()
{
    return getpid();
}
