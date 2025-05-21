/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** IPizza
*/

#ifndef IPIZZA_HPP_
#define IPIZZA_HPP_

#include <memory>
#include <string>
#include <vector>

enum PizzaType { Regina = 1, Margarita = 2, Americana = 4, Fantasia = 8 };

enum PizzaSize { S = 1, M = 2, L = 4, XL = 8, XXL = 16 };

enum Ingredient {
    Dough,
    Tomato,
    Gruyere,
    Ham,
    Mushrooms,
    Steak,
    Eggplant,
    GoatCheese,
    ChiefLove
};

class IPizza {
public:
    virtual ~IPizza() = default;

    virtual PizzaType getType() const = 0;
    virtual PizzaSize getSize() const = 0;
    virtual int getQuantity() const = 0;
    virtual float getBakingTime() const = 0;
    virtual std::vector<Ingredient> getIngredients() const = 0;
    virtual std::string getName() const = 0;
    virtual void pack() const = 0;
    virtual void setMultiplier(float multiplier) = 0;
    static std::unique_ptr<IPizza> unpack();
};

#endif /* !IPIZZA_HPP_ */
