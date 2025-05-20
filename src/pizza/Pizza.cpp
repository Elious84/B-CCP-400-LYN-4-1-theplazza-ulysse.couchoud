/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Pizza
*/

#include "../../include/pizza/Pizza.hpp"

Pizza::Pizza(PizzaType type, PizzaSize size, int quantity,
    float baseBakingTime, const std::string &name)
    : type(type), size(size), quantity(quantity),
      baseBakingTime(baseBakingTime), name(name)
{
}

PizzaType Pizza::getType() const
{
    return type;
}

PizzaSize Pizza::getSize() const
{
    return size;
}

int Pizza::getQuantity() const
{
    return quantity;
}

float Pizza::getBakingTime(float multiplier) const
{
    return baseBakingTime * multiplier;
}

std::vector<Ingredient> Pizza::getIngredients() const
{
    return ingredients;
}

std::string Pizza::getName() const
{
    return name;
}

// void Pizza::pack(/* votre structure de données */) const
// {
//     // Implémentation commune de la sérialisation
//     // À compléter selon votre choix de structure de données pour l'IPC
// }

MargaritaPizza::MargaritaPizza(PizzaSize size, int quantity)
    : Pizza(PizzaType::Margarita, size, quantity, 1.0f, "Margarita")
{
    ingredients = {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere};
}

ReginaPizza::ReginaPizza(PizzaSize size, int quantity)
    : Pizza(PizzaType::Regina, size, quantity, 2.0f, "Regina")
{
    ingredients = {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere,
        Ingredient::Ham, Ingredient::Mushrooms};
}

AmericanaPizza::AmericanaPizza(PizzaSize size, int quantity)
    : Pizza(PizzaType::Americana, size, quantity, 2.0f, "Americana")
{
    ingredients = {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere,
        Ingredient::Steak};
}

FantasiaPizza::FantasiaPizza(PizzaSize size, int quantity)
    : Pizza(PizzaType::Fantasia, size, quantity, 4.0f, "Fantasia")
{
    ingredients = {Ingredient::Dough, Ingredient::Tomato, Ingredient::Eggplant,
        Ingredient::GoatCheese, Ingredient::ChiefLove};
}
