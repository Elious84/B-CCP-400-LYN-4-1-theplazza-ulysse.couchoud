/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** IPC
*/

#pragma once
#include <sys/types.h>
#include <sys/stat.h>
#include <string>
#include <iostream>

class IPC {
    public:
        IPC(const std::string path, bool isWriter);
        ~IPC();

        bool send(const std::string msg);
        std::string receive();
        void close();

        class Error : public std::exception {
            public:
                Error(std::string errorMsg);
                ~Error() noexcept = default;
                void setError(std::string errorMsg);
                virtual const char *what() const noexcept override;
            private:
                std::string _errorMsg;
        };
    protected:
    private:
        int _fd;
        std::string _path;
        bool _isWriter;
};
