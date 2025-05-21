/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** reception
*/
#include <mutex>
#include <vector>

#ifndef RECEPTION_HPP_
    #define RECEPTION_HPP_

class Reception {
    private:
        float cookingMultiplier;
        int cooksPerKitchen;
        mutable std::mutex _mutex{};
        bool _is_lock = false;
        int regenerationTime;
    public:
        std::vector<std::shared_ptr<IPizza>> _inPizzas;
        std::vector<std::shared_ptr<IPizza>> _outPizzas;
        Reception(float cookingMultiplier, int cooksPerKitchen, int regenerationTime);
        ~Reception();
        void toggleLock();
        float getMultiplier() const;
        int getRegenTime() const;
};

#endif /* !RECEPTION_HPP_ */
