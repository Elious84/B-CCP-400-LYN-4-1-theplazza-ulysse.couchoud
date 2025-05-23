/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** OrderParser
*/

#include "../include/OrderParser.hpp"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>

std::vector<PizzaOrder> OrderParser::parseOrder(const std::string &orderStr)
{
    std::vector<PizzaOrder> orders;
    std::istringstream iss(orderStr);
    std::string pizzaStr;

    while (std::getline(iss, pizzaStr, ';')) {
        // Remove leading/trailing whitespace
        pizzaStr.erase(0, pizzaStr.find_first_not_of(" \t"));
        pizzaStr.erase(pizzaStr.find_last_not_of(" \t") + 1);

        if (pizzaStr.empty())
            continue;

        std::istringstream pizzaStream(pizzaStr);
        std::string typeStr, sizeStr, quantityStr;

        if (pizzaStream >> typeStr >> sizeStr >> quantityStr) {
            PizzaOrder order;
            order.type = parseType(typeStr);
            order.size = parseSize(sizeStr);
            order.quantity = parseQuantity(quantityStr);
            orders.push_back(order);
        }
    }

    return orders;
}

std::vector<std::shared_ptr<Pizza>> OrderParser::createPizzas(
    const std::vector<PizzaOrder> &orders)
{
    std::vector<std::shared_ptr<Pizza>> pizzas;

    for (const auto &order : orders) {
        for (int i = 0; i < order.quantity; ++i) {
            pizzas.push_back(std::make_shared<Pizza>(order.type, order.size));
        }
    }

    return pizzas;
}

PizzaType OrderParser::parseType(const std::string &typeStr)
{
    std::string lowerType = typeStr;
    std::transform(lowerType.begin(), lowerType.end(), lowerType.begin(),
        ::tolower);

    if (lowerType == "regina")
        return PizzaType::Regina;
    if (lowerType == "margarita")
        return PizzaType::Margarita;
    if (lowerType == "americana")
        return PizzaType::Americana;
    if (lowerType == "fantasia")
        return PizzaType::Fantasia;

    throw std::invalid_argument("Unknown pizza type: " + typeStr);
}

PizzaSize OrderParser::parseSize(const std::string &sizeStr)
{
    if (sizeStr == "S")
        return PizzaSize::S;
    if (sizeStr == "M")
        return PizzaSize::M;
    if (sizeStr == "L")
        return PizzaSize::L;
    if (sizeStr == "XL")
        return PizzaSize::XL;
    if (sizeStr == "XXL")
        return PizzaSize::XXL;

    throw std::invalid_argument("Unknown pizza size: " + sizeStr);
}

int OrderParser::parseQuantity(const std::string &quantityStr)
{
    if (quantityStr.empty() || quantityStr[0] != 'x') {
        throw std::invalid_argument("Invalid quantity format: " + quantityStr);
    }

    std::string numberStr = quantityStr.substr(1);
    int quantity = std::stoi(numberStr);

    if (quantity <= 0 || quantity > 99) {
        throw std::invalid_argument("Invalid quantity range: " + quantityStr);
    }

    return quantity;
}
