// /*
// ** EPITECH PROJECT, 2025
// ** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
// ** File description:
// ** reception
// */

// #include "../../include/reception/reception.hpp"
// #include "../../include/Parser.hpp"
// #include <algorithm>
// #include <chrono>
// #include <ctime>
// #include <iomanip>
// #include <iostream>
// #include <sstream>

// Reception::Reception(float cookingTimeMultiplier, int numCooksPerKitchen,
//     int regenerationTimeMs)
//     : _cookingTimeMultiplier(cookingTimeMultiplier),
//       _numCooksPerKitchen(numCooksPerKitchen),
//       _regenerationTimeMs(regenerationTimeMs), _nextKitchenId(1),
//       _running(true)
// {

//     // Ouvrir le fichier de log
//     _logFile.open("plazza.log", std::ios::out | std::ios::app);

//     if (!_logFile.is_open()) {
//         std::cerr << "Warning: Could not open log file" << std::endl;
//     }

//     // Créer la première cuisine
//     createKitchen();

//     // Démarrer le thread de vérification du statut
//     _statusThread.start([this]() { statusCheckFunction(); });

//     log("Reception started");
// }

// Reception::~Reception()
// {
//     _running = false;

//     // Attendre la fin du thread de vérification du statut
//     if (_statusThread.joinable()) {
//         _statusThread.join();
//     }

//     // Fermer toutes les cuisines
//     Lock lock(_kitchensMutex);
//     for (auto &kitchen : _kitchens) {
//         if (kitchen->process && kitchen->active) {
//             kitchen->process->kill(SIGTERM);
//         }
//     }

//     // Fermer le fichier de log
//     if (_logFile.is_open()) {
//         _logFile.close();
//     }

//     log("Reception stopped");
// }

// void Reception::start()
// {
//     std::cout << "Welcome to Plazza!" << std::endl;
//     std::cout
//         << "Enter pizza orders in the format: TYPE SIZE NUMBER [; TYPE SIZE NUMBER]*"
//         << std::endl;
//     std::cout << "Example: regina XXL x2; fantasia M x3; margarita S x1"
//               << std::endl;
//     std::cout << "Enter 'status' to see the status of kitchens" << std::endl;
//     std::cout << "Enter 'exit' or 'quit' to exit" << std::endl;

//     std::string input;

//     while (_running) {
//         std::cout << "> ";
//         std::getline(std::cin, input);

//         // Vérifier si la commande est vide
//         if (input.empty()) {
//             continue;
//         }

//         // Traiter les commandes spéciales
//         if (Parser::isStatusCommand(input)) {
//             displayStatus();
//         } else if (Parser::isExitCommand(input)) {
//             exit();
//             break;
//         } else {
//             // Traiter la commande comme une commande de pizzas
//             processOrder(input);
//         }

//         // Traiter les messages des cuisines
//         processKitchenMessages();
//     }
// }

// void Reception::processOrder(const std::string &input)
// {
//     // Analyser la commande
//     std::vector<Pizza> pizzas = Parser::parsePizzaOrder(input);

//     if (pizzas.empty()) {
//         std::cout
//             << "Invalid order format. Please use: TYPE SIZE NUMBER [; TYPE SIZE NUMBER]*"
//             << std::endl;
//         return;
//     }

//     log("Received order: " + input);

//     // Créer un ID pour la commande
//     int orderId = _completedOrders.size() + 1;
//     _completedOrders[orderId] = std::vector<Pizza>();

//     // Traiter chaque pizza
//     for (const auto &pizza : pizzas) {
//         // Trouver une cuisine pour cette pizza
//         KitchenInfo *kitchen = getKitchenForPizza(pizza);

//         if (!kitchen) {
//             std::cerr << "Error: Could not find a kitchen for pizza"
//                       << std::endl;
//             continue;
//         }

//         // Envoyer la pizza à la cuisine
//         Message message(PIZZA_ORDER, pizza.pack());
//         kitchen->ipc->send(message);

//         // Incrémenter le nombre de pizzas en attente pour cette cuisine
//         kitchen->pendingPizzas++;

//         std::cout << "Sent " << Pizza::getTypeName(pizza.getType()) << " "
//                   << Pizza::getSizeName(pizza.getSize()) << " to Kitchen "
//                   << kitchen->id << std::endl;
//     }
// }

// void Reception::displayStatus()
// {
//     Lock lock(_kitchensMutex);

//     std::cout << "===== Kitchen Status =====" << std::endl;

//     if (_kitchens.empty()) {
//         std::cout << "No kitchens available" << std::endl;
//     } else {
//         for (const auto &kitchen : _kitchens) {
//             if (kitchen->active) {
//                 // Demander le statut à la cuisine
//                 Message message(KITCHEN_STATUS, "");
//                 kitchen->ipc->send(message);
//             } else {
//                 std::cout << "Kitchen " << kitchen->id << ": Inactive"
//                           << std::endl;
//             }
//         }
//     }

//     std::cout << "=========================" << std::endl;
// }

// KitchenInfo *Reception::getKitchenForPizza(const Pizza &pizza)
// {
//     Lock lock(_kitchensMutex);

//     // Trouver la cuisine la moins occupée qui peut accepter la pizza
//     KitchenInfo *bestKitchen = nullptr;
//     size_t minLoad = std::numeric_limits<size_t>::max();

//     for (auto &kitchen : _kitchens) {
//         if (kitchen->active && kitchen->pendingPizzas < kitchen->capacity) {
//             // Cette cuisine peut accepter la pizza
//             if (kitchen->pendingPizzas < minLoad) {
//                 bestKitchen = kitchen.get();
//                 minLoad = kitchen->pendingPizzas;
//             }
//         }
//     }

//     // Si aucune cuisine disponible, en créer une nouvelle
//     if (!bestKitchen) {
//         bestKitchen = createKitchen();
//     }

//     return bestKitchen;
// }

// KitchenInfo *Reception::createKitchen()
// {
//     int kitchenId = _nextKitchenId++;
//     std::string ipcName = "plazza_kitchen_" + std::to_string(kitchenId);

//     // Créer l'information de la cuisine
//     auto kitchenInfo = std::make_unique<KitchenInfo>(kitchenId);

//     // Créer le processus de la cuisine
//     kitchenInfo->process =
//         std::make_unique<Process>("Kitchen_" + std::to_string(kitchenId));

//     // Créer l'IPC pour la communication avec la cuisine
//     kitchenInfo->ipc =
//         std::unique_ptr<IPCManager>(UnixSocketIPC::createServer(ipcName));

//     // Démarrer le processus de la cuisine
//     kitchenInfo->process->fork([kitchenId, this, ipcName]() {
//         // Code exécuté par le processus enfant (cuisine)
//         Kitchen kitchen(kitchenId, _numCooksPerKitchen, _regenerationTimeMs,
//             _cookingTimeMultiplier, ipcName);
//         return kitchen.run();
//     });

//     // Initialiser les informations de la cuisine
//     kitchenInfo->pendingPizzas = 0;
//     kitchenInfo->capacity =
//         2 * _numCooksPerKitchen;// 2*N pizzas selon l'énoncé
//     kitchenInfo->active = true;

//     // Ajouter la cuisine à la liste
//     KitchenInfo *result = kitchenInfo.get();
//     _kitchens.push_back(std::move(kitchenInfo));

//     std::cout << "Created Kitchen " << kitchenId << std::endl;
//     log("Created Kitchen " + std::to_string(kitchenId));

//     return result;
// }

// void Reception::closeKitchen(int kitchenId)
// {
//     Lock lock(_kitchensMutex);

//     // Trouver la cuisine
//     auto it = std::find_if(_kitchens.begin(), _kitchens.end(),
//         [kitchenId](const std::unique_ptr<KitchenInfo> &kitchen) {
//             return kitchen->id == kitchenId;
//         });

//     if (it != _kitchens.end() && (*it)->active) {
//         // Marquer la cuisine comme inactive
//         (*it)->active = false;

//         // Fermer l'IPC
//         (*it)->ipc->close();

//         std::cout << "Closed Kitchen " << kitchenId << std::endl;
//         log("Closed Kitchen " + std::to_string(kitchenId));
//     }
// }

// void Reception::processKitchenMessages()
// {
//     Lock lock(_kitchensMutex);

//     for (auto &kitchen : _kitchens) {
//         if (!kitchen->active) {
//             continue;
//         }

//         Message message;
//         while (kitchen->ipc->receive(message, 0)) {
//             if (message.type == PIZZA_READY) {
//                 // Format du message: kitchenId:pizzaType:pizzaSize
//                 std::stringstream ss(message.data);
//                 std::string part;

//                 // Lire l'ID de la cuisine
//                 std::getline(ss, part, ':');
//                 int kitchenId = std::stoi(part);

//                 // Lire le type de pizza
//                 std::getline(ss, part, ':');
//                 PizzaType type = static_cast<PizzaType>(std::stoi(part));

//                 // Lire la taille de pizza
//                 std::getline(ss, part, ':');
//                 PizzaSize size = static_cast<PizzaSize>(std::stoi(part));

//                 // Décrémenter le nombre de pizzas en attente pour cette cuisine
//                 if (kitchen->pendingPizzas > 0) {
//                     kitchen->pendingPizzas--;
//                 }

//                 // Ajouter la pizza à la commande correspondante
//                 Lock orderLock(_ordersMutex);
//                 for (auto &order : _completedOrders) {
//                     // Pour simplifier, nous ajoutons la pizza à la première commande
//                     Pizza pizza(type, size);
//                     order.second.push_back(pizza);

//                     std::cout << "Pizza " << Pizza::getTypeName(type) << " "
//                               << Pizza::getSizeName(size) << " from Kitchen "
//                               << kitchenId << " is ready!" << std::endl;

//                     log("Pizza " + Pizza::getTypeName(type) + " "
//                         + Pizza::getSizeName(size) + " from Kitchen "
//                         + std::to_string(kitchenId) + " is ready");

//                     break;
//                 }
//             } else if (message.type == KITCHEN_STATUS) {
//                 // Format du message: kitchenId:status
//                 std::string status =
//                     message.data.substr(message.data.find(':') + 1);
//                 std::cout << status << std::endl;
//             } else if (message.type == KITCHEN_CLOSING) {
//                 // Format du message: kitchenId
//                 int kitchenId = std::stoi(message.data);
//                 closeKitchen(kitchenId);
//             }
//         }
//     }
// }

// void Reception::log(const std::string &message)
// {
//     if (!_logFile.is_open()) {
//         return;
//     }

//     // Obtenir l'heure actuelle
//     auto now = std::chrono::system_clock::now();
//     auto time = std::chrono::system_clock::to_time_t(now);

//     _logFile << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
//              << " - " << message << std::endl;
// }

// void Reception::exit()
// {
//     _running = false;
//     std::cout << "Exiting Plazza..." << std::endl;
// }

// void Reception::statusCheckFunction()
// {
//     while (_running) {
//         // Vérifier périodiquement le statut des cuisines
//         processKitchenMessages();

//         // Attendre un peu
//         Thread::sleep(1000);
//     }
// }
