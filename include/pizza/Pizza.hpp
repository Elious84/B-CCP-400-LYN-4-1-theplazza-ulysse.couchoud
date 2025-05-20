/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Pizza
*/

#ifndef PIZZA_HPP_
#define PIZZA_HPP_

#include "IPizza.hpp"
#include <memory>
#include <string>
#include <vector>

class Pizza : public IPizza {
protected:
    PizzaType type;
    PizzaSize size;
    int quantity;
    std::vector<Ingredient> ingredients;
    float baseBakingTime;
    std::string name;

public:
    Pizza(PizzaType type, PizzaSize size, int quantity, float baseBakingTime,
        const std::string &name);
    virtual ~Pizza() = default;
    PizzaType getType() const override;
    PizzaSize getSize() const override;
    int getQuantity() const override;
    float getBakingTime(float multiplier) const override;
    std::vector<Ingredient> getIngredients() const override;
    std::string getName() const override;
    // void pack(/* votre structure de données */) const override;
};

class MargaritaPizza : public Pizza {
public:
    MargaritaPizza(PizzaSize size, int quantity = 1);
};

class ReginaPizza : public Pizza {
public:
    ReginaPizza(PizzaSize size, int quantity = 1);
};

class AmericanaPizza : public Pizza {
public:
    AmericanaPizza(PizzaSize size, int quantity = 1);
};

class FantasiaPizza : public Pizza {
public:
    FantasiaPizza(PizzaSize size, int quantity = 1);
};

#endif /* !PIZZA_HPP_ */
