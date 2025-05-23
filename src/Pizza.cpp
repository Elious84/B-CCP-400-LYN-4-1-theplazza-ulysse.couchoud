/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Pizza
*/

#include "../include/Pizza.hpp"
#include <sstream>

Pizza::Pizza(PizzaType type, PizzaSize size) : _type(type), _size(size)
{
    initializeIngredients();
    initializeCookingTime();
}

std::string Pizza::getTypeName() const
{
    switch (_type) {
        case PizzaType::Regina:
            return "regina";
        case PizzaType::Margarita:
            return "margarita";
        case PizzaType::Americana:
            return "americana";
        case PizzaType::Fantasia:
            return "fantasia";
        default:
            return "unknown";
    }
}

std::string Pizza::getSizeName() const
{
    switch (_size) {
        case PizzaSize::S:
            return "S";
        case PizzaSize::M:
            return "M";
        case PizzaSize::L:
            return "L";
        case PizzaSize::XL:
            return "XL";
        case PizzaSize::XXL:
            return "XXL";
        default:
            return "unknown";
    }
}

void Pizza::initializeIngredients()
{
    _ingredients.clear();

    // Common ingredients
    _ingredients.push_back(Ingredient::Dough);
    _ingredients.push_back(Ingredient::Tomato);

    switch (_type) {
        case PizzaType::Margarita:
            _ingredients.push_back(Ingredient::Gruyere);
            break;
        case PizzaType::Regina:
            _ingredients.push_back(Ingredient::Gruyere);
            _ingredients.push_back(Ingredient::Ham);
            _ingredients.push_back(Ingredient::Mushrooms);
            break;
        case PizzaType::Americana:
            _ingredients.push_back(Ingredient::Gruyere);
            _ingredients.push_back(Ingredient::Steak);
            break;
        case PizzaType::Fantasia:
            _ingredients.push_back(Ingredient::Eggplant);
            _ingredients.push_back(Ingredient::GoatCheese);
            _ingredients.push_back(Ingredient::ChiefLove);
            break;
    }
}

void Pizza::initializeCookingTime()
{
    switch (_type) {
        case PizzaType::Margarita:
            _cookingTime = std::chrono::milliseconds(1000);
            break;
        case PizzaType::Regina:
        case PizzaType::Americana:
            _cookingTime = std::chrono::milliseconds(2000);
            break;
        case PizzaType::Fantasia:
            _cookingTime = std::chrono::milliseconds(4000);
            break;
    }
}

std::string Pizza::serialize() const
{
    std::ostringstream oss;
    oss << static_cast<int>(_type) << ":" << static_cast<int>(_size);
    return oss.str();
}

Pizza Pizza::deserialize(const std::string &data)
{
    std::istringstream iss(data);
    std::string typeStr, sizeStr;

    if (std::getline(iss, typeStr, ':') && std::getline(iss, sizeStr)) {
        PizzaType type = static_cast<PizzaType>(std::stoi(typeStr));
        PizzaSize size = static_cast<PizzaSize>(std::stoi(sizeStr));
        return Pizza(type, size);
    }

    throw std::runtime_error("Failed to deserialize pizza");
}
