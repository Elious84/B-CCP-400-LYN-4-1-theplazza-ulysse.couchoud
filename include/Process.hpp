/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Process
*/

#ifndef PROCESS_HPP_
#define PROCESS_HPP_

#ifndef PROCESS_HPP
    #define PROCESS_HPP

    #include <functional>
    #include <string>
    #include <sys/types.h>

// Encapsulation des processus
class Process {
private:
    pid_t _pid;
    bool _isChild;
    std::string _name;

public:
    Process(const std::string &name = "Unnamed");
    ~Process();

    // Interdiction de copier un processus
    Process(const Process &) = delete;
    Process &operator=(const Process &) = delete;

    // Déplacer est OK
    Process(Process &&other);
    Process &operator=(Process &&other);

    // Méthodes pour la gestion des processus
    pid_t fork(std::function<int()> childFunction);
    void waitForChild();
    void kill(int signal);

    // Getters
    pid_t getPid() const
    {
        return _pid;
    }
    bool isChild() const
    {
        return _isChild;
    }
    const std::string &getName() const
    {
        return _name;
    }

    // Méthode statique pour obtenir le pid du processus courant
    static pid_t getCurrentPid();
};

#endif // PROCESS_HPP
#endif /* !PROCESS_HPP_ */
