/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Parser
*/

#include "../include/Parser.hpp"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <regex>
#include <sstream>

// Fonction auxiliaire pour convertir une chaîne en minuscules
static std::string toLower(const std::string &str)
{
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return result;
}

// Fonction auxiliaire pour vérifier si une chaîne est un nombre
static bool isNumber(const std::string &str)
{
    return !str.empty() && std::all_of(str.begin(), str.end(), ::isdigit);
}

std::vector<Pizza> Parser::parsePizzaOrder(const std::string &input)
{
    std::vector<Pizza> pizzas;

    // Vérifier si la commande est valide
    if (!isValidPizzaOrder(input)) {
        return pizzas;
    }

    // Séparer la commande en parties
    std::stringstream ss(input);
    std::string part;

    while (std::getline(ss, part, ';')) {
        // Supprimer les espaces superflus
        part.erase(0, part.find_first_not_of(" \t"));
        part.erase(part.find_last_not_of(" \t") + 1);

        // Analyser la partie
        std::stringstream partStream(part);
        std::string type, size, number;

        partStream >> type >> size >> number;

        // Vérifier que le nombre commence par 'x'
        if (number.size() < 2 || number[0] != 'x') {
            continue;
        }

        // Extraire le nombre après le 'x'
        std::string countStr = number.substr(1);
        if (!isNumber(countStr)) {
            continue;
        }

        int count = std::stoi(countStr);

        // Obtenir le type de pizza
        PizzaType pizzaType = getPizzaTypeFromName(type);
        if (pizzaType == 0) {
            continue;
        }

        // Obtenir la taille de pizza
        PizzaSize pizzaSize = getPizzaSizeFromName(size);
        if (pizzaSize == 0) {
            continue;
        }

        // Ajouter les pizzas à la liste
        for (int i = 0; i < count; ++i) {
            pizzas.emplace_back(pizzaType, pizzaSize);
        }
    }

    return pizzas;
}

bool Parser::isValidPizzaOrder(const std::string &input)
{
    // Vérifier si la commande est vide
    if (input.empty()) {
        return false;
    }

    // Construire l'expression régulière pour la grammaire
    // S := TYPE SIZE NUMBER [; TYPE SIZE NUMBER]*
    // TYPE := [ a .. zA .. Z ]+
    // SIZE := S | M | L | XL | XXL
    // NUMBER := x [1..9][0..9]*
    std::regex pattern(
        "([a-zA-Z]+)\\s+(S|M|L|XL|XXL)\\s+x([1-9][0-9]*)(\\s*;\\s*([a-zA-Z]+)\\s+(S|M|L|XL|XXL)\\s+x([1-9][0-9]*))*");

    return std::regex_match(input, pattern);
}

PizzaType Parser::getPizzaTypeFromName(const std::string &name)
{
    std::string lowerName = toLower(name);

    if (lowerName == "regina") {
        return Regina;
    } else if (lowerName == "margarita") {
        return Margarita;
    } else if (lowerName == "americana") {
        return Americana;
    } else if (lowerName == "fantasia") {
        return Fantasia;
    }

    return static_cast<PizzaType>(0);
}

PizzaSize Parser::getPizzaSizeFromName(const std::string &name)
{
    std::string upperName = name;
    std::transform(upperName.begin(), upperName.end(), upperName.begin(),
        ::toupper);

    if (upperName == "S") {
        return S;
    } else if (upperName == "M") {
        return M;
    } else if (upperName == "L") {
        return L;
    } else if (upperName == "XL") {
        return XL;
    } else if (upperName == "XXL") {
        return XXL;
    }

    return static_cast<PizzaSize>(0);
}

std::string Parser::getPizzaTypeName(PizzaType type)
{
    switch (type) {
        case Regina:
            return "Regina";
        case Margarita:
            return "Margarita";
        case Americana:
            return "Americana";
        case Fantasia:
            return "Fantasia";
        default:
            return "Unknown";
    }
}

std::string Parser::getPizzaSizeName(PizzaSize size)
{
    switch (size) {
        case S:
            return "S";
        case M:
            return "M";
        case L:
            return "L";
        case XL:
            return "XL";
        case XXL:
            return "XXL";
        default:
            return "Unknown";
    }
}

bool Parser::isStatusCommand(const std::string &input)
{
    std::string lowerInput = toLower(input);
    return lowerInput == "status";
}

bool Parser::isExitCommand(const std::string &input)
{
    std::string lowerInput = toLower(input);
    return lowerInput == "exit" || lowerInput == "quit";
}
