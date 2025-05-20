/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** IMutex
*/

#pragma once

class IMutex {
    public:
        virtual ~IMutex() = default;
        virtual void lock() = 0;
        virtual void unlock() = 0;
        virtual bool trylock() = 0;

    protected:
    private:
};
