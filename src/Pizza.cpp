/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Pizza - Version avec pack/unpack
*/

#include "../include/Pizza.hpp"
#include <sstream>
#include <stdexcept>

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

    // Tous les pizzas ont de la pâte et de la tomate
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

// Méthodes pack/unpack conformes au sujet
std::string Pizza::pack() const
{
    std::ostringstream oss;
    oss << static_cast<int>(_type) << ":" << static_cast<int>(_size) << ":"
        << _cookingTime.count();
    return oss.str();
}

void Pizza::unpack(const std::string &data)
{
    std::istringstream iss(data);
    std::string typeStr, sizeStr, timeStr;

    if (std::getline(iss, typeStr, ':') && std::getline(iss, sizeStr, ':')
        && std::getline(iss, timeStr)) {

        _type = static_cast<PizzaType>(std::stoi(typeStr));
        _size = static_cast<PizzaSize>(std::stoi(sizeStr));
        _cookingTime = std::chrono::milliseconds(std::stoll(timeStr));

        initializeIngredients();
    } else {
        throw std::runtime_error("Failed to unpack pizza data");
    }
}

std::string Pizza::serialize() const
{
    return pack();
}

Pizza Pizza::deserialize(const std::string &data)
{
    Pizza pizza(PizzaType::Margarita, PizzaSize::S);// Pizza temporaire
    pizza.unpack(data);
    return pizza;
}
