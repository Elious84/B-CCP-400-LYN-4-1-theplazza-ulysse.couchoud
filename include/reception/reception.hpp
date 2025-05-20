/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** reception
*/

#ifndef RECEPTION_HPP_
    #define RECEPTION_HPP_

class Reception {
    private:
        float cookingMultiplier;
        int cooksPerKitchen;
        int regenerationTime;
    public:
        Reception(float cookingMultiplier, int cooksPerKitchen, int regenerationTime);
        ~Reception();
    private:
    };

#endif /* !RECEPTION_HPP_ */
