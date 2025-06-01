/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Pizza - Version avec pack/unpack
*/

#ifndef PIZZA_HPP_
#define PIZZA_HPP_

#pragma once
#include "Serialization.hpp"
#include <chrono>
#include <string>
#include <vector>

enum class PizzaType {
    Regina = 1,
    Margarita = 2,
    Americana = 4,
    Fantasia = 8
};

enum class PizzaSize { S = 1, M = 2, L = 4, XL = 8, XXL = 16 };

enum class Ingredient {
    Dough = 1,
    Tomato = 2,
    Gruyere = 4,
    Ham = 8,
    Mushrooms = 16,
    Steak = 32,
    Eggplant = 64,
    GoatCheese = 128,
    ChiefLove = 256
};

class Pizza : public Serializable<Pizza> {
public:
    Pizza(PizzaType type, PizzaSize size);
    ~Pizza() = default;

    PizzaType getType() const
    {
        return _type;
    }
    PizzaSize getSize() const
    {
        return _size;
    }
    std::string getTypeName() const;
    std::string getSizeName() const;
    std::vector<Ingredient> getIngredients() const
    {
        return _ingredients;
    }
    std::chrono::milliseconds getCookingTime() const
    {
        return _cookingTime;
    }

    void setCookingTime(std::chrono::milliseconds time)
    {
        _cookingTime = time;
    }

    std::string pack() const override;
    void unpack(const std::string &data) override;

    std::string serialize() const;
    static Pizza deserialize(const std::string &data);

private:
    PizzaType _type;
    PizzaSize _size;
    std::vector<Ingredient> _ingredients;
    std::chrono::milliseconds _cookingTime;

    void initializeIngredients();
    void initializeCookingTime();
};

#endif /* !PIZZA_HPP_ */
