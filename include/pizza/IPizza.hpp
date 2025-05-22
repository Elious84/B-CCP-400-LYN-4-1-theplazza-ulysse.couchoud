/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** IPizza
*/

#ifndef IPIZZA_HPP
    #define IPIZZA_HPP
    #define ENUM_TO_STRING(enum_val) #enum_val

#include <memory>
#include <string>
#include <vector>

enum PizzaType { Regina = 1, Margarita = 2, Americana = 4, Fantasia = 8 };

enum PizzaSize { S = 1, M = 2, L = 4, XL = 8, XXL = 16 };

enum Ingredient {
    Dough,
    Tomato,
    Gruyere,
    Ham,
    Mushrooms,
    Steak,
    Eggplant,
    GoatCheese,
    ChiefLove
};

inline const char* PizzaTypeToString(PizzaType type) {
    switch (type) {
        case Regina: return "Regina";
        case Margarita: return "Margarita";
        case Americana: return "Americana";
        case Fantasia: return "Fantasia";
        default: return "Unknown";
    }
}

inline const char* PizzaSizeToString(PizzaSize size) {
    switch (size) {
        case S: return "S";
        case M: return "M";
        case L: return "L";
        case XL: return "XL";
        case XXL: return "XXL";
        default: return "Unknown";
    }
}

inline const char* IngredientToString(Ingredient ingredient) {
    switch (ingredient) {
        case Dough: return "Dough";
        case Tomato: return "Tomato";
        case Gruyere: return "Gruyere";
        case Ham: return "Ham";
        case Mushrooms: return "Mushrooms";
        case Steak: return "Steak";
        case Eggplant: return "Eggplant";
        case GoatCheese: return "GoatCheese";
        case ChiefLove: return "ChiefLove";
        default: return "Unknown";
    }
}

class IPizza {
public:
    virtual ~IPizza() = default;

    virtual PizzaType getType() const = 0;
    virtual PizzaSize getSize() const = 0;
    virtual int getQuantity() const = 0;
    virtual float getBakingTime() const = 0;
    virtual std::vector<Ingredient> getIngredients() const = 0;
    virtual std::string getName() const = 0;
    virtual void pack() const = 0;
    virtual void setMultiplier(float multiplier) = 0;
    static std::unique_ptr<IPizza> unpack();
};

#endif /* !IPIZZA_HPP_ */
