# Explication ultra-détaillée du code Plazza

## 1. Main.cpp - Point d'entrée du programme

### En-tête du fichier
```cpp
/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Main
*/
```
**Détail :** 
- Standard EPITECH : école d'informatique française
- B-CCP-400 : code du module (probablement "C++ avancé")
- LYN : campus de Lyon
- 4-1 : année et semestre
- theplazza : nom du projet (simulateur de pizzeria)

### Includes et dépendances
```cpp
#include "../include/reception/reception.hpp"
```
**Détail :** Inclut la classe Reception qui est le cœur du système. Le chemin relatif `../include/` indique une structure de projet organisée avec séparation headers/sources.

```cpp
#include <cstdlib>   // Pour atof(), atoi(), exit()
#include <cstring>   // Pour manipulation de chaînes C
#include <iostream>  // Pour std::cout, std::cerr
#include <string>    // Pour std::string
```

### Fonction d'aide printUsage
```cpp
void printUsage(const std::string &programName)
{
    std::cout
        << "Usage: " << programName
        << " <cooking_time_multiplier> <cooks_per_kitchen> <ingredient_regen_time_ms>"
        << std::endl;
}
```
**Détail minutieux :**
- Prend le nom du programme (`argv[0]`) en paramètre
- Affiche la syntaxe exacte attendue
- Utilise `const std::string &` pour éviter la copie inutile
- `std::endl` force le flush du buffer de sortie

### Validation des arguments - Nombres flottants
```cpp
bool isValidFloat(const char *str)
{
    char *endptr = nullptr;
    strtof(str, &endptr, 10);
    return *endptr == '\0';
}
```
**Analyse détaillée :**
- `strtof()` : convertit une chaîne C en float
- `endptr` : pointeur vers le premier caractère non converti
- Si `*endptr == '\0'`, toute la chaîne a été convertie (donc valide)
- Gère automatiquement les cas : "1.5" ✓, "1.5abc" ✗, "abc" ✗

### Validation des arguments - Entiers
```cpp
bool isValidInt(const char *str)
{
    char *endptr = nullptr;
    strtol(str, &endptr, 10);
    return *endptr == '\0';
}
```
**Analyse détaillée :**
- `strtol()` : convertit en long int
- Base 10 explicite (3e paramètre)
- Même principe que `isValidFloat`

### Fonction principale - Vérification du nombre d'arguments
```cpp
int main(int argc, char *argv[])
{
    if (argc != 4) {
        printUsage(argv[0]);
        return 84;
    }
```
**Détail :**
- `argc` doit être exactement 4 : programme + 3 arguments
- Code de retour 84 : convention EPITECH pour "erreur d'usage"

### Validation et conversion - Multiplicateur de temps
```cpp
if (!isValidFloat(argv[1])) {
    std::cerr << "Error: cooking_time_multiplier must be a valid number"
              << std::endl;
    return 84;
}
float cookingTimeMultiplier = atof(argv[1]);
if (cookingTimeMultiplier < 0) {
    std::cerr << "Error: cooking_time_multiplier must be non-negative"
              << std::endl;
    return 84;
}
```
**Analyse métier :**
- Multiplicateur de temps de cuisson (ex: 2.0 = deux fois plus lent)
- Doit être positif ou nul (0 = cuisson instantanée)
- `atof()` pour la conversion finale après validation

### Validation - Nombre de cuisiniers
```cpp
if (!isValidInt(argv[2])) {
    std::cerr << "Error: cooks_per_kitchen must be a valid integer"
              << std::endl;
    return 84;
}
int numCooksPerKitchen = atoi(argv[2]);
if (numCooksPerKitchen <= 0) {
    std::cerr << "Error: cooks_per_kitchen must be positive" << std::endl;
    return 84;
}
```
**Logique métier :**
- Nombre de cuisiniers par cuisine
- Doit être strictement positif (au moins 1 cuisinier)
- Influence la capacité : capacité = 2 × numCooksPerKitchen

### Validation - Temps de régénération
```cpp
if (!isValidInt(argv[3])) {
    std::cerr << "Error: ingredient_regen_time_ms must be a valid integer"
              << std::endl;
    return 84;
}
int regenerationTimeMs = atoi(argv[3]);
if (regenerationTimeMs <= 0) {
    std::cerr << "Error: ingredient_regen_time_ms must be positive"
              << std::endl;
    return 84;
}
```
**Concept métier :**
- Temps en millisecondes pour régénérer les ingrédients
- Simule le réapprovisionnement des cuisines
- Plus c'est long, plus il faut attendre entre les pizzas

### Lancement du système
```cpp
Reception reception(cookingTimeMultiplier, numCooksPerKitchen,
    regenerationTimeMs);
reception.start();

return 0;
```
**Détail :**
- Crée l'instance centrale du système
- `start()` bloque jusqu'à la fermeture
- Retour 0 = succès

## 2. Parser.hpp - Interface d'analyse syntaxique

### Guards d'inclusion
```cpp
#ifndef PARSER_HPP
#define PARSER_HPP
```
**Détail technique :**
- Évite l'inclusion multiple du même header
- Technique classique en C/C++

### Dépendances
```cpp
#include "pizza/Pizza.hpp"  // Définitions PizzaType, PizzaSize
#include <string>           // std::string
#include <vector>           // std::vector
```

### Classe Parser - Conception
```cpp
class Parser {
public:
    // Toutes les méthodes sont statiques
```
**Design pattern :**
- Classe utilitaire (utility class)
- Pas d'état interne, donc méthodes statiques
- Responsabilité unique : parsing des commandes

### Méthodes de parsing principal
```cpp
static std::vector<Pizza> parsePizzaOrder(const std::string &input);
static bool isValidPizzaOrder(const std::string &input);
```
**Rôles :**
- `parsePizzaOrder` : convertit texte → objets Pizza
- `isValidPizzaOrder` : validation syntaxique préalable

### Méthodes de conversion
```cpp
static PizzaType getPizzaTypeFromName(const std::string &name);
static PizzaSize getPizzaSizeFromName(const std::string &name);
static std::string getPizzaTypeName(PizzaType type);
static std::string getPizzaSizeName(PizzaSize size);
```
**Design :**
- Bidirectionnalité : enum ↔ string
- Encapsulation de la logique de conversion

### Méthodes de détection de commandes
```cpp
static bool isStatusCommand(const std::string &input);
static bool isExitCommand(const std::string &input);
```
**Utilité :**
- Distingue les commandes système des commandes pizza
- Interface uniforme pour toutes les validations

## 3. Parser.cpp - Implémentation du parsing

### Fonctions auxiliaires locales
```cpp
static std::string toLower(const std::string &str)
{
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return result;
}
```
**Analyse technique :**
- `static` = fonction privée au fichier (.cpp)
- `std::transform` : algorithme STL pour transformation élément par élément
- Lambda `[](unsigned char c)` : fonction anonyme
- `unsigned char` : évite les comportements indéfinis avec caractères non-ASCII

### Validation numérique
```cpp
static bool isNumber(const std::string &str)
{
    return !str.empty() && std::all_of(str.begin(), str.end(), ::isdigit);
}
```
**Détail :**
- `std::all_of` : retourne true si TOUS les éléments satisfont la condition
- `::isdigit` : fonction globale C (scope global explicite)
- Vérifie que la chaîne n'est pas vide ET ne contient que des chiffres

### Parsing principal - Structure générale
```cpp
std::vector<Pizza> Parser::parsePizzaOrder(const std::string &input)
{
    std::vector<Pizza> pizzas;

    if (!isValidPizzaOrder(input)) {
        return pizzas;  // Vecteur vide si invalide
    }
```
**Pattern de validation :**
- Validation préalable avec regex
- Retour de container vide en cas d'erreur
- Évite les exceptions pour les erreurs d'usage

### Découpage par séparateur
```cpp
std::stringstream ss(input);
std::string part;

while (std::getline(ss, part, ';')) {
```
**Technique :**
- `std::stringstream` : traite une string comme un flux
- `std::getline(stream, string, delimiter)` : lecture jusqu'au délimiteur
- Permet de traiter "pizza1; pizza2; pizza3"

### Nettoyage des espaces
```cpp
part.erase(0, part.find_first_not_of(" \t"));
part.erase(part.find_last_not_of(" \t") + 1);
```
**Algorithme de trim :**
- `find_first_not_of(" \t")` : premier caractère non-espace/tab
- `erase(0, position)` : supprime du début jusqu'à position
- `find_last_not_of(" \t") + 1` : position après le dernier caractère utile
- `erase(position)` : supprime de position jusqu'à la fin

### Extraction des composants
```cpp
std::stringstream partStream(part);
std::string type, size, number;

partStream >> type >> size >> number;
```
**Parsing par espaces :**
- Opérateur `>>` ignore automatiquement les espaces
- Extrait "regina XXL x2" → type="regina", size="XXL", number="x2"

### Validation du format nombre
```cpp
if (number.size() < 2 || number[0] != 'x') {
    continue;  // Ignore cette partie si format incorrect
}

std::string countStr = number.substr(1);
if (!isNumber(countStr)) {
    continue;
}

int count = std::stoi(countStr);
```
**Validation stricte :**
- Vérifie format "x[nombre]"
- `substr(1)` : tout sauf le premier caractère
- `std::stoi` : conversion string → int (C++11)

### Conversion et validation des types
```cpp
PizzaType pizzaType = getPizzaTypeFromName(type);
if (pizzaType == 0) {  // 0 = type invalide
    continue;
}

PizzaSize pizzaSize = getPizzaSizeFromName(size);
if (pizzaSize == 0) {  // 0 = taille invalide
    continue;
}
```
**Convention :**
- Énumérations commencent à 1, 0 réservé pour "invalide"
- `continue` : ignore l'élément invalide, continue avec les suivants

### Création des objets Pizza
```cpp
for (int i = 0; i < count; ++i) {
    pizzas.emplace_back(pizzaType, pizzaSize);
}
```
**Optimisation :**
- `emplace_back` : construit l'objet directement dans le vecteur
- Plus efficace que `push_back` avec constructeur temporaire

### Validation par expression régulière
```cpp
bool Parser::isValidPizzaOrder(const std::string &input)
{
    if (input.empty()) {
        return false;
    }

    std::regex pattern(
        "([a-zA-Z]+)\\s+(S|M|L|XL|XXL)\\s+x([1-9][0-9]*)(\\s*;\\s*([a-zA-Z]+)\\s+(S|M|L|XL|XXL)\\s+x([1-9][0-9]*))*");

    return std::regex_match(input, pattern);
}
```

**Décomposition de la regex :**
1. `([a-zA-Z]+)` : **Groupe 1** - Type de pizza (lettres uniquement)
2. `\\s+` : **Espaces obligatoires** (un ou plusieurs)
3. `(S|M|L|XL|XXL)` : **Groupe 2** - Taille (alternatives exactes)
4. `\\s+` : **Espaces obligatoires**
5. `x([1-9][0-9]*)` : **"x" + nombre** commençant par 1-9, suivi de 0-9
6. `(\\s*;\\s*([a-zA-Z]+)\\s+(S|M|L|XL|XXL)\\s+x([1-9][0-9]*))*` : **Répétition** pour "pizza1; pizza2; pizza3..."

**Pourquoi cette regex :**
- Validation AVANT parsing lourd
- Rejette rapidement les formats invalides
- Garantit que le parsing détaillé réussira

### Conversions nom → énumération
```cpp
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

    return static_cast<PizzaType>(0);  // Invalide
}
```
**Robustesse :**
- Conversion en minuscules pour insensibilité à la casse
- Accepte "REGINA", "regina", "Regina"
- `static_cast<PizzaType>(0)` : valeur sentinelle pour erreur

### Conversion taille
```cpp
PizzaSize Parser::getPizzaSizeFromName(const std::string &name)
{
    std::string upperName = name;
    std::transform(upperName.begin(), upperName.end(), upperName.begin(),
        ::toupper);

    if (upperName == "S") return S;
    else if (upperName == "M") return M;
    else if (upperName == "L") return L;
    else if (upperName == "XL") return XL;
    else if (upperName == "XXL") return XXL;

    return static_cast<PizzaSize>(0);
}
```
**Logique inverse :**
- Conversion en MAJUSCULES (tailles habituellement en caps)
- Accepte "s", "S", "m", "M", etc.

### Conversions énumération → nom
```cpp
std::string Parser::getPizzaTypeName(PizzaType type)
{
    switch (type) {
        case Regina: return "Regina";
        case Margarita: return "Margarita";
        case Americana: return "Americana";
        case Fantasia: return "Fantasia";
        default: return "Unknown";
    }
}
```
**Utilité :**
- Affichage convivial des types
- Logs et messages utilisateur
- `default` case pour sécurité

### Détection des commandes système
```cpp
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
```
**Flexibilité utilisateur :**
- "STATUS", "status", "Status" → tous acceptés
- Deux mots pour quitter : "exit" OU "quit"

## 4. reception.hpp - Architecture du système

### Structure KitchenInfo - Encapsulation d'une cuisine
```cpp
struct KitchenInfo {
    int id;                           // Identifiant unique
    std::unique_ptr<Process> process; // Processus système
    std::unique_ptr<IPC> ipc;        // Canal de communication
    size_t pendingPizzas;            // Pizzas en cours
    size_t capacity;                 // Capacité maximale
    bool active;                     // État actif/inactif

    KitchenInfo(int kitchenId)
        : id(kitchenId), pendingPizzas(0), capacity(0), active(false)
    {
    }
};
```

**Design en détail :**
- `struct` au lieu de `class` : membres publics par défaut
- `std::unique_ptr` : gestion automatique de mémoire, propriété exclusive
- `size_t` : type non-signé pour les compteurs (jamais négatif)
- Constructeur avec initializer list : efficace et lisible

### Classe Reception - Membres privés
```cpp
class Reception {
private:
    // Paramètres de configuration
    float _cookingTimeMultiplier;    // Facteur de vitesse de cuisson
    int _numCooksPerKitchen;         // Cuisiniers par cuisine
    int _regenerationTimeMs;         // Temps de régénération ingrédients

    // Gestion des cuisines
    std::vector<std::unique_ptr<KitchenInfo>> _kitchens;  // Liste des cuisines
    Mutex _kitchensMutex;                                 // Protection thread-safe

    // Gestion des commandes
    std::map<int, std::vector<Pizza>> _completedOrders;   // Commandes terminées
    Mutex _ordersMutex;                                   // Protection thread-safe

    // Système de logging
    std::ofstream _logFile;          // Fichier de log
    
    // État du système
    int _nextKitchenId;              // Prochain ID de cuisine
    ThreadPool _statusThread;        // Thread de surveillance
    bool _running;                   // État marche/arrêt
```

**Analyse architecturale :**
- **Séparation des responsabilités** : configuration, cuisines, commandes, logging
- **Thread safety** : un mutex par groupe de données partagées
- **RAII** : `std::unique_ptr` pour gestion automatique des ressources
- **Encapsulation** : tout en privé, interface publique contrôlée

### Interface publique
```cpp
public:
    Reception(float cookingTimeMultiplier, int numCooksPerKitchen,
        int regenerationTimeMs);
    ~Reception();
    
    // Méthodes principales
    void start();                                        // Boucle principale
    void processOrder(const std::string &input);        // Traitement commande
    void displayStatus();                               // Affichage état
    
    // Gestion des cuisines
    KitchenInfo *getKitchenForPizza(const Pizza &pizza); // Allocation cuisine
    KitchenInfo *createKitchen();                       // Création cuisine
    void closeKitchen(int kitchenId);                   // Fermeture cuisine
    
    // Communication et utilitaires
    void processKitchenMessages();                      // Messages IPC
    void log(const std::string &message);              // Logging
    void exit();                                        // Arrêt propre
```

**Principes respectés :**
- Interface minimale et cohérente
- Méthodes publiques exposent les fonctionnalités métier
- Pas d'exposition des détails d'implémentation

## 5. reception.cpp - Implémentation complète

### Constructeur - Initialisation système
```cpp
Reception::Reception(float cookingTimeMultiplier, int numCooksPerKitchen,
    int regenerationTimeMs)
    : _cookingTimeMultiplier(cookingTimeMultiplier),
      _numCooksPerKitchen(numCooksPerKitchen),
      _regenerationTimeMs(regenerationTimeMs), 
      _nextKitchenId(1),                    // Premier ID = 1
      _running(true)                        // Système actif
{
```
**Initializer list :**
- Plus efficace que l'assignation dans le corps
- Initialisation directe des membres
- Ordre respecte l'ordre de déclaration dans la classe

### Ouverture du fichier de log
```cpp
_logFile.open("plazza.log", std::ios::out | std::ios::app);

if (!_logFile.is_open()) {
    std::cerr << "Warning: Could not open log file" << std::endl;
}
```
**Gestion d'erreur souple :**
- `std::ios::out | std::ios::app` : écriture + ajout en fin
- Avertissement seulement (non-bloquant)
- Le programme continue même sans log

### Création cuisine initiale et thread de surveillance
```cpp
createKitchen();  // Au moins une cuisine disponible

_statusThread.start([this]() { statusCheckFunction(); });

log("Reception started");
```
**Stratégie de démarrage :**
- Cuisine créée proactivement (pas d'attente première commande)
- Thread de surveillance en arrière-plan
- Lambda avec capture `[this]` : accès aux membres de l'instance

### Destructeur - Nettoyage complet
```cpp
Reception::~Reception()
{
    _running = false;  // Signal d'arrêt pour tous les threads

    if (_statusThread.joinable()) {
        _statusThread.join();  // Attendre fin du thread
    }
```
**Arrêt propre des threads :**
- Signal d'arrêt AVANT join()
- Vérification `joinable()` pour éviter les erreurs

### Fermeture des processus enfants
```cpp
Lock lock(_kitchensMutex);  // Protection accès concurrent
for (auto &kitchen : _kitchens) {
    if (kitchen->process && kitchen->active) {
        kitchen->process->kill(SIGTERM);  // Terminaison propre
    }
}
```
**Nettoyage processus :**
- `SIGTERM` : signal de terminaison propre (vs `SIGKILL`)
- Vérification double : processus existe ET cuisine active
- Protection mutex obligatoire

### Boucle principale interactive
```cpp
void Reception::start()
{
    std::cout << "Welcome to Plazza!" << std::endl;
    std::cout << "Enter pizza orders in the format: TYPE SIZE NUMBER [; TYPE SIZE NUMBER]*" << std::endl;
    std::cout << "Example: regina XXL x2; fantasia M x3; margarita S x1" << std::endl;
    std::cout << "Enter 'status' to see the status of kitchens" << std::endl;
    std::cout << "Enter 'exit' or 'quit' to exit" << std::endl;
```
**UX (User Experience) :**
- Message d'accueil convivial
- Instructions claires avec exemples
- Toutes les commandes disponibles listées

### Boucle de traitement des commandes
```cpp
std::string input;

while (_running) {
    std::cout << "> ";             // Prompt visuel
    std::getline(std::cin, input); // Lecture ligne complète

    if (input.empty()) {
        continue;  // Ignore lignes vides
    }
```
**Interface robuste :**
- `std::getline` : lit toute la ligne (espaces inclus)
- Gestion des lignes vides gracieuse

### Dispatch des commandes
```cpp
if (Parser::isStatusCommand(input)) {
    displayStatus();
} else if (Parser::isExitCommand(input)) {
    exit();
    break;
} else {
    processOrder(input);  // Par défaut : commande pizza
}

processKitchenMessages();  // Traitement messages à chaque tour
```
**Pattern Command :**
- Délégation au Parser pour l'identification
- Traitement spécialisé par type de commande
- Messages traités systématiquement

### Traitement des commandes pizza
```cpp
void Reception::processOrder(const std::string &input)
{
    std::vector<Pizza> pizzas = Parser::parsePizzaOrder(input);

    if (pizzas.empty()) {
        std::cout << "Invalid order format. Please use: TYPE SIZE NUMBER [; TYPE SIZE NUMBER]*" << std::endl;
        return;
    }
```
**Validation et feedback :**
- Délégation complète au Parser
- Message d'erreur informatif
- Return early pattern (sortie rapide si erreur)

### Création ID de commande
```cpp
log("Received order: " + input);

int orderId = _completedOrders.size() + 1;  // ID simple incrémental
_completedOrders[orderId] = std::vector<Pizza>();  // Initialisation vide
```
**Tracking des commandes :**
- ID basé sur la taille de la map (simple mais efficace)
- Pré-création de l'entrée pour la commande

### Allocation et envoi des pizzas
```cpp
for (const auto &pizza : pizzas) {
    KitchenInfo *kitchen = getKitchenForPizza(pizza);

    if (!kitchen) {
        std::cerr << "Error: Could not find a kitchen for pizza" << std::endl;
        continue;  // Continue avec les autres pizzas
    }

    Message message(PIZZA_ORDER, pizza.pack());
    kitchen->ipc->send(message);

    kitchen->pendingPizzas++;  // Compteur local

    std::cout << "Sent " << Pizza::getTypeName(pizza.getType()) << " "
              << Pizza::getSizeName(pizza.getSize()) << " to Kitchen "
              << kitchen->id << std::endl;
}
```
**Traitement robuste :**
- Chaque pizza traitée individuellement
- Erreur sur une pizza n'affecte pas les autres
- `pizza.pack()` : sérialisation pour transport IPC
- Feedback immédiat à l'utilisateur

### Affichage du statut
```cpp
void Reception::displayStatus()
{
    Lock lock(_kitchensMutex);  // Protection lecture

    std::cout << "===== Kitchen Status =====" << std::endl;

    if (_kitchens.empty()) {
        std::cout << "No kitchens available" << std::endl;
    } else {
        for (const auto &kitchen : _kitchens) {
            if (kitchen->active) {
                Message message(KITCHEN_STATUS, "");
                kitchen->ipc->send(message);  // Demande asynchrone
            } else {
                std::cout << "Kitchen " << kitchen->id << ": Inactive" << std::endl;
            }
        }
    }
}
```
**Communication asynchrone :**
- Envoi de demandes de statut à toutes les cuisines actives
- Réponses traitées dans `processKitchenMessages()`
- Affichage immédiat pour les cuisines inactives

### Algorithme d'allocation des cuisines
```cpp
KitchenInfo *Reception::getKitchenForPizza(const Pizza &pizza)
{
    Lock lock(_kitchensMutex);

    KitchenInfo *bestKitchen = nullptr;
    size_t minLoad = std::numeric_limits<size_t>::max();  // Valeur maximale

    for (auto &kitchen : _kitchens) {
        if (kitchen->active && kitchen->pendingPizzas < kitchen->capacity) {
            if (kitchen->pendingPizzas < minLoad) {
                bestKitchen = kitchen.get();  // Pointeur vers l'objet géré
                minLoad = kitchen->pendingPizzas;
            }
        }
    }

    if (!bestKitchen) {
        bestKitchen = createKitchen();  // Création à la demande
    }

    return bestKitchen;
}
```

**Algorithme de load balancing :**
1. **Recherche** : cuisine active avec capacité disponible
2. **Optimisation** : cuisine la moins chargée
3. **Scalabilité** : création automatique si toutes surchargées
4. **Performance** : `std::numeric_limits<size_t>::max()` pour initialisation

### Création dynamique de cuisine
```cpp
KitchenInfo *Reception::createKitchen()
{
    int kitchenId = _nextKitchenId++;  // ID unique et incrémentation
    std::string ipcName = "plazza_kitchen_" + std::to_string(kitchenId);

    auto kitchenInfo = std::make_unique<KitchenInfo>(kitchenId);
```
**Génération d'identifiants :**
- ID séquentiel simple mais efficace
- Nom IPC unique par cuisine
- `std::make_unique` : création directe du smart pointer

### Création du processus et IPC
```cpp
kitchenInfo->process = std::make_unique<Process>("Kitchen_" + std::to_string(kitchenId));

kitchenInfo->ipc = std::unique_ptr<IPCManager>(UnixSocketIPC::createServer(ipcName));
```
**Architecture multi-processus :**
- Processus nommé pour debugging
- Unix Socket IPC : communication rapide et locale
- Server-side : Reception écoute, Kitchen se connecte

### Fork et exécution du processus enfant
```cpp
kitchenInfo->process->fork([kitchenId, this, ipcName]() {
    Kitchen kitchen(kitchenId, _numCooksPerKitchen, _regenerationTimeMs,
        _cookingTimeMultiplier, ipcName);
    return kitchen.run();
});
```
**Capture lambda détaillée :**
- `kitchenId` : copie (valeur)
- `this` : pointeur vers Reception (accès aux membres)
- `ipcName` : copie de la chaîne
- Code exécuté dans le processus enfant uniquement

### Finalisation de la cuisine
```cpp
kitchenInfo->pendingPizzas = 0;
kitchenInfo->capacity = 2 * _numCooksPerKitchen;  // Règle métier : 2×N
kitchenInfo->active = true;

KitchenInfo *result = kitchenInfo.get();  // Pointeur avant move
_kitchens.push_back(std::move(kitchenInfo));  // Transfert de propriété

std::cout << "Created Kitchen " << kitchenId << std::endl;
log("Created Kitchen " + std::to_string(kitchenId));

return result;
}
```
**Move semantics :**
- `kitchenInfo.get()` : récupère le pointeur AVANT le move
- `std::move()` : transfert de propriété vers le vecteur
- `result` reste valide car pointe vers l'objet transféré

### Fermeture de cuisine
```cpp
void Reception::closeKitchen(int kitchenId)
{
    Lock lock(_kitchensMutex);

    auto it = std::find_if(_kitchens.begin(), _kitchens.end(),
        [kitchenId](const std::unique_ptr<KitchenInfo> &kitchen) {
            return kitchen->id == kitchenId;
        });

    if (it != _kitchens.end() && (*it)->active) {
        (*it)->active = false;    // Marquage inactif
        (*it)->ipc->close();      // Fermeture IPC

        std::cout << "Closed Kitchen " << kitchenId << std::endl;
        log("Closed Kitchen " + std::to_string(kitchenId));
    }
}
```
**Algorithme de recherche :**
- `std::find_if` : recherche avec prédicat personnalisé
- Lambda capture `kitchenId` par valeur
- Pas de suppression physique : garde l'historique
- Fermeture IPC pour libérer les ressources

### Traitement des messages IPC - Structure générale
```cpp
void Reception::processKitchenMessages()
{
    Lock lock(_kitchensMutex);

    for (auto &kitchen : _kitchens) {
        if (!kitchen->active) {
            continue;  // Ignore cuisines inactives
        }

        Message message;
        while (kitchen->ipc->receive(message, 0)) {  // 0 = non-bloquant
```
**Pattern de traitement :**
- Protection mutex sur toute la durée
- Boucle `while` : vide complètement la queue de messages
- Traitement non-bloquant : n'attend pas de messages

### Traitement message PIZZA_READY
```cpp
if (message.type == PIZZA_READY) {
    // Format: "kitchenId:pizzaType:pizzaSize"
    std::stringstream ss(message.data);
    std::string part;

    // Parsing séquentiel par délimiteur
    std::getline(ss, part, ':');
    int kitchenId = std::stoi(part);

    std::getline(ss, part, ':');
    PizzaType type = static_cast<PizzaType>(std::stoi(part));

    std::getline(ss, part, ':');
    PizzaSize size = static_cast<PizzaSize>(std::stoi(part));
```
**Protocole de communication :**
- Format fixe : ID:TYPE:SIZE
- Parsing robuste avec stringstream
- Conversion explicite vers énumérations

### Mise à jour des compteurs et notifications
```cpp
    if (kitchen->pendingPizzas > 0) {
        kitchen->pendingPizzas--;  // Décrément sécurisé
    }

    // Ajout à la première commande (simplification)
    Lock orderLock(_ordersMutex);
    for (auto &order : _completedOrders) {
        Pizza pizza(type, size);
        order.second.push_back(pizza);

        std::cout << "Pizza " << Pizza::getTypeName(type) << " "
                  << Pizza::getSizeName(size) << " from Kitchen "
                  << kitchenId << " is ready!" << std::endl;

        log("Pizza " + Pizza::getTypeName(type) + " "
            + Pizza::getSizeName(size) + " from Kitchen "
            + std::to_string(kitchenId) + " is ready");

        break;  // Une seule commande modifiée
    }
}
```
**Gestion des états :**
- Double protection mutex (cuisines + commandes)
- Vérification de cohérence des compteurs
- Notification immédiate utilisateur + logging
- **Note :** logique simplifiée pour le prototype

### Traitement des autres types de messages
```cpp
} else if (message.type == KITCHEN_STATUS) {
    std::string status = message.data.substr(message.data.find(':') + 1);
    std::cout << status << std::endl;
} else if (message.type == KITCHEN_CLOSING) {
    int kitchenId = std::stoi(message.data);
    closeKitchen(kitchenId);
}
```
**Types de messages :**
- `KITCHEN_STATUS` : réponse à demande de statut
- `KITCHEN_CLOSING` : notification de fermeture autonome
- Traitement spécialisé par type

### Système de logging avec timestamp
```cpp
void Reception::log(const std::string &message)
{
    if (!_logFile.is_open()) {
        return;  // Échec silencieux si pas de log
    }

    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    _logFile << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
             << " - " << message << std::endl;
}
```
**Logging professionnel :**
- `std::chrono` : API moderne C++11 pour le temps
- `std::put_time` : formatage direct dans le flux
- Format ISO 8601 : standard international
- Flush automatique avec `std::endl`

### Fonction d'arrêt
```cpp
void Reception::exit()
{
    _running = false;
    std::cout << "Exiting Plazza..." << std::endl;
}
```
**Arrêt propre :**
- Signal global d'arrêt
- Message utilisateur informatif

### Thread de surveillance continue
```cpp
void Reception::statusCheckFunction()
{
    while (_running) {
        processKitchenMessages();  // Traitement périodique
        Thread::sleep(1000);       // Pause 1 seconde
    }
}
```
**Surveillance en arrière-plan :**
- Traitement continu des messages
- Évite les blocages dans la boucle principale
- Fréquence raisonnable (1Hz)

---

# ANALYSE COMPLÈTE DU PARSING DANS LE PROJET

## 1. **QU'EST-CE QUE LE PARSING DANS CE CONTEXTE ?**

Le parsing dans ce projet Plazza est **l'analyse syntaxique et sémantique** des commandes utilisateur pour les convertir en objets métier exploitables par le système. C'est un **interpréteur de mini-langage** pour les commandes de pizzeria.

## 2. **LES DIFFÉRENTS NIVEAUX DE PARSING**

### **Niveau 1 : Parsing des arguments en ligne de commande (Main.cpp)**
```bash
./plazza 2.0 4 1000
         ↑   ↑  ↑
         │   │  └─ temps_régénération (int)
         │   └──── cuisiniers_par_cuisine (int) 
         └────────── multiplicateur_temps (float)
```

**Techniques utilisées :**
- **Validation de type** : `isValidFloat()`, `isValidInt()`
- **Conversion sécurisée** : `strtof()`, `strtol()` avec vérification `endptr`
- **Validation métier** : valeurs positives, cohérence logique

### **Niveau 2 : Parsing des commandes interactive (Parser.cpp)**
```
regina XXL x2; fantasia M x3; margarita S x1
│      │   │   │        │ │   │         │ │
│      │   │   │        │ │   │         │ └─ quantité
│      │   │   │        │ │   │         └─── taille  
│      │   │   │        │ │   └───────────── type
│      │   │   │        │ └─────────────────── quantité
│      │   │   │        └───────────────────── taille
│      │   │   └────────────────────────────── type
│      │   └────────────────────────────────── quantité
│      └────────────────────────────────────── taille
└───────────────────────────────────────────── type
```

## 3. **GRAMMAIRE FORMELLE IMPLÉMENTÉE**

Le Parser implémente cette grammaire **BNF (Backus-Naur Form)** :

```bnf
<commande>     ::= <pizza_simple> ( ";" <pizza_simple> )*
<pizza_simple> ::= <type> <espace> <taille> <espace> <quantité>
<type>         ::= "regina" | "margarita" | "americana" | "fantasia"
<taille>       ::= "S" | "M" | "L" | "XL" | "XXL"
<quantité>     ::= "x" <nombre>
<nombre>       ::= [1-9][0-9]*
<espace>       ::= [ \t]+
```

## 4. **PIPELINE DE PARSING DÉTAILLÉ**

### **Étape 1 : Validation syntaxique (Regex)**
```cpp
std::regex pattern(
    "([a-zA-Z]+)\\s+(S|M|L|XL|XXL)\\s+x([1-9][0-9]*)"
    "(\\s*;\\s*([a-zA-Z]+)\\s+(S|M|L|XL|XXL)\\s+x([1-9][0-9]*))*"
);
```

**Décomposition regex :**
- `([a-zA-Z]+)` : **Capture groupe 1** - nom pizza (lettres seulement)
- `\\s+` : **espaces obligatoires** (protection contre collage)
- `(S|M|L|XL|XXL)` : **alternative exacte** pour tailles
- `x([1-9][0-9]*)` : **format quantité** (commence par 1-9, pas de zéro leading)
- `(\\s*;\\s*...)*` : **répétition optionnelle** avec séparateur point-virgule

### **Étape 2 : Tokenisation (Découpage)**
```cpp
// Input: "regina XXL x2; fantasia M x3"
std::stringstream ss(input);
std::string part;

while (std::getline(ss, part, ';')) {
    // part = "regina XXL x2"  puis  " fantasia M x3"
}
```

### **Étape 3 : Nettoyage (Trim)**
```cpp
// " fantasia M x3" → "fantasia M x3"
part.erase(0, part.find_first_not_of(" \t"));           // trim left
part.erase(part.find_last_not_of(" \t") + 1);           // trim right
```

### **Étape 4 : Extraction des composants**
```cpp
std::stringstream partStream(part);
std::string type, size, number;
partStream >> type >> size >> number;
// type="fantasia", size="M", number="x3"
```

### **Étape 5 : Validation et conversion sémantique**
```cpp
// Validation format quantité
if (number.size() < 2 || number[0] != 'x') continue;
std::string countStr = number.substr(1);  // "3"
if (!isNumber(countStr)) continue;
int count = std::stoi(countStr);          // 3

// Conversion type pizza
PizzaType pizzaType = getPizzaTypeFromName(type);  // "fantasia" → Fantasia(4)
if (pizzaType == 0) continue;  // Type invalide

// Conversion taille pizza  
PizzaSize pizzaSize = getPizzaSizeFromName(size);  // "M" → M(2)
if (pizzaSize == 0) continue;  // Taille invalide
```

### **Étape 6 : Instanciation des objets métier**
```cpp
for (int i = 0; i < count; ++i) {
    pizzas.emplace_back(pizzaType, pizzaSize);  // Crée 3 objets Pizza(Fantasia, M)
}
```

## 5. **TECHNIQUES DE PARSING AVANCÉES UTILISÉES**

### **A) Parsing avec Lookahead (Validation préalable)**
```cpp
if (!isValidPizzaOrder(input)) {
    return pizzas;  // Vecteur vide
}
```
- **Avantage** : Évite le parsing coûteux si format invalide
- **Pattern** : Fail-fast validation

### **B) Parsing tolérant aux erreurs**
```cpp
if (pizzaType == 0) {
    continue;  // Ignore cette pizza, continue avec les suivantes
}
```
- **Robustesse** : Une pizza invalide n'annule pas toute la commande
- **UX** : Traite le maximum possible de la saisie utilisateur

### **C) Parsing bidirectionnel**
```cpp
// String → Enum
PizzaType getPizzaTypeFromName(const std::string &name);

// Enum → String  
std::string getPizzaTypeName(PizzaType type);
```
- **Utilité** : Affichage convivial, sérialisation, debugging

### **D) Parsing insensible à la casse**
```cpp
std::string lowerName = toLower(name);
if (lowerName == "regina") return Regina;
```
- **Flexibilité** : "REGINA", "regina", "Regina" → tous acceptés

## 6. **GESTION DES ERREURS DE PARSING**

### **Hiérarchie des validations :**
1. **Syntaxe générale** (regex) → rejet complet
2. **Format quantité** (x[nombre]) → ignore pizza
3. **Type pizza valide** → ignore pizza  
4. **Taille pizza valide** → ignore pizza

### **Stratégies de récupération :**
```cpp
// Erreur locale : continue
if (pizzaType == 0) {
    continue;  // Pizza suivante
}

// Erreur globale : arrêt
if (!isValidPizzaOrder(input)) {
    return pizzas;  // Commande entière rejetée
}
```

## 7. **PARSING DES COMMANDES SYSTÈME**

### **Parsing des méta-commandes :**
```cpp
bool isStatusCommand(const std::string &input) {
    std::string lowerInput = toLower(input);
    return lowerInput == "status";
}

bool isExitCommand(const std::string &input) {
    std::string lowerInput = toLower(input);
    return lowerInput == "exit" || lowerInput == "quit";
}
```

**Pattern de dispatch :**
```cpp
if (Parser::isStatusCommand(input)) {
    displayStatus();
} else if (Parser::isExitCommand(input)) {
    exit();
} else {
    processOrder(input);  // Par défaut : parsing pizza
}
```

## 8. **PARSING DES MESSAGES IPC**

### **Protocole de communication structuré :**
```cpp
// Format: "kitchenId:pizzaType:pizzaSize"
std::stringstream ss(message.data);
std::string part;

std::getline(ss, part, ':');  // ID cuisine
int kitchenId = std::stoi(part);

std::getline(ss, part, ':');  // Type pizza  
PizzaType type = static_cast<PizzaType>(std::stoi(part));

std::getline(ss, part, ':');  // Taille pizza
PizzaSize size = static_cast<PizzaSize>(std::stoi(part));
```

## 9. **POURQUOI CE PARSING EST CRUCIAL DANS L'ARCHITECTURE**

### **A) Séparation des responsabilités**
- **UI Layer** : Collecte des chaînes brutes
- **Parser Layer** : Transformation syntaxique  
- **Business Layer** : Logique métier avec objets typés

### **B) Sécurité et robustesse**
- **Validation stricte** : Empêche les données corrompues
- **Types forts** : Énumérations vs chaînes
- **Isolation des erreurs** : Parser absorbe les erreurs de format

### **C) Extensibilité**
- **Nouveau type pizza** : Ajout dans l'énumération + Parser
- **Nouvelle commande** : Nouveau `isXxxCommand()`
- **Nouveau format** : Modification regex centralisée

### **D) Testabilité**
- **Parser isolé** : Tests unitaires faciles
- **Mocking possible** : Interface Parser pure
- **Cas limites** : Nombreux cas d'erreur testables

## 10. **ÉVOLUTION POSSIBLE DU PARSING**

### **Améliorations architecturales :**

1. **Parser générique** :
```cpp
template<typename T>
class CommandParser {
    virtual std::vector<T> parse(const std::string& input) = 0;
};
```

2. **AST (Abstract Syntax Tree)** :
```cpp
struct CommandNode {
    CommandType type;
    std::vector<std::unique_ptr<ParameterNode>> parameters;
};
```

3. **Parser combinators** :
```cpp
auto pizzaParser = type() >> spaces() >> size() >> spaces() >> quantity();
auto commandParser = pizzaParser % semicolon();
```

Le parsing dans ce projet Plazza est donc un **système complet d'interprétation de commandes** qui transforme le langage naturel utilisateur en objets métier exploitables, avec une architecture robuste, extensible et maintenable.