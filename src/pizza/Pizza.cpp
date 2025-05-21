/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Pizza
*/

#include "../../include/pizza/Pizza.hpp"

Pizza::Pizza(PizzaType type, PizzaSize size, int quantity,
    float baseBakingTime, const std::string &name)
    : _type(type), _size(size), _quantity(quantity),
      _baseBakingTime(baseBakingTime), _name(name)
{
}

PizzaType Pizza::getType() const
{
    return _type;
}

PizzaSize Pizza::getSize() const
{
    return _size;
}

int Pizza::getQuantity() const
{
    return _quantity;
}

float Pizza::getBakingTime() const
{
    return _baseBakingTime * _multiplier;
}

std::vector<Ingredient> Pizza::getIngredients() const
{
    return _ingredients;
}

std::string Pizza::getName() const
{
    return _name;
}

void Pizza::setMultiplier(float multiplier)
{
    _multiplier = multiplier;
}
// void Pizza::pack(/* votre structure de données */) const
// {
//     // Implémentation commune de la sérialisation
//     // À compléter selon votre choix de structure de données pour l'IPC
// }

MargaritaPizza::MargaritaPizza(PizzaSize size, int quantity)
    : Pizza(PizzaType::Margarita, size, quantity, 1.0f, "Margarita")
{
    _ingredients = {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere};
}

ReginaPizza::ReginaPizza(PizzaSize size, int quantity)
    : Pizza(PizzaType::Regina, size, quantity, 2.0f, "Regina")
{
    _ingredients = {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere,
        Ingredient::Ham, Ingredient::Mushrooms};
}

AmericanaPizza::AmericanaPizza(PizzaSize size, int quantity)
    : Pizza(PizzaType::Americana, size, quantity, 2.0f, "Americana")
{
    _ingredients = {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere,
        Ingredient::Steak};
}

FantasiaPizza::FantasiaPizza(PizzaSize size, int quantity)
    : Pizza(PizzaType::Fantasia, size, quantity, 4.0f, "Fantasia")
{
    _ingredients = {Ingredient::Dough, Ingredient::Tomato, Ingredient::Eggplant,
        Ingredient::GoatCheese, Ingredient::ChiefLove};
}
