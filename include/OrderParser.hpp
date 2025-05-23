/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** OrderParser
*/

#ifndef ORDERPARSER_HPP_
#define ORDERPARSER_HPP_

#pragma once
#include "Pizza.hpp"
#include <string>
#include <vector>
#include <memory>

struct PizzaOrder {
    PizzaType type;
    PizzaSize size;
    int quantity;
};

class OrderParser {
public:
    static std::vector<PizzaOrder> parseOrder(const std::string& orderStr);
    static std::vector<std::shared_ptr<Pizza>> createPizzas(const std::vector<PizzaOrder>& orders);

private:
    static PizzaType parseType(const std::string& typeStr);
    static PizzaSize parseSize(const std::string& sizeStr);
    static int parseQuantity(const std::string& quantityStr);
};

#endif /* !ORDERPARSER_HPP_ */
