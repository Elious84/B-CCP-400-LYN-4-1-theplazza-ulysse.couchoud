/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Parser
*/

#ifndef PARSER_HPP
#define PARSER_HPP

#include "pizza/Pizza.hpp"
#include <string>
#include <vector>

// Classe pour analyser les commandes de pizzas
class Parser {
public:
    // Analyser une commande et retourner la liste des pizzas
    static std::vector<Pizza> parsePizzaOrder(const std::string &input);

    // Vérifier si une commande est valide
    static bool isValidPizzaOrder(const std::string &input);

    // Obtenir le type de pizza à partir du nom
    static PizzaType getPizzaTypeFromName(const std::string &name);

    // Obtenir la taille de pizza à partir du nom
    static PizzaSize getPizzaSizeFromName(const std::string &name);

    // Obtenir le nom du type de pizza
    static std::string getPizzaTypeName(PizzaType type);

    // Obtenir le nom de la taille de pizza
    static std::string getPizzaSizeName(PizzaSize size);

    // Analyser une commande de statut
    static bool isStatusCommand(const std::string &input);

    // Analyser une commande de quitter
    static bool isExitCommand(const std::string &input);
};

#endif /* !PARSER_HPP_ */
