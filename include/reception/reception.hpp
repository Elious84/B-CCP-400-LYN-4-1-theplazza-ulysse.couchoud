// /*
// ** EPITECH PROJECT, 2025
// ** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
// ** File description:
// ** reception
// */

// #include <vector>
// #include <map>
// #include <memory>
// #include <fstream>
// #include "../pizza/Pizza.hpp"
// #include "../Mutex.hpp"
// #include "../Process.hpp"
// #include "../ipc/IPC.hpp"
// #include "../ThreadPool.hpp"

// #ifndef RECEPTION_HPP_
//     #define RECEPTION_HPP_

// struct KitchenInfo {
//     int id;
//     std::unique_ptr<Process> process;
//     std::unique_ptr<IPC> ipc;
//     size_t pendingPizzas;
//     size_t capacity;
//     bool active;

//     KitchenInfo(int kitchenId)
//         : id(kitchenId), pendingPizzas(0), capacity(0), active(false)
//     {
//     }
// };

// class Reception {
// private:
//     float _cookingTimeMultiplier;
//     int _numCooksPerKitchen;
//     int _regenerationTimeMs;
//     std::vector<std::unique_ptr<KitchenInfo>> _kitchens;
//     Mutex _kitchensMutex;
//     std::map<int, std::vector<Pizza>> _completedOrders;
//     Mutex _ordersMutex;
//     std::ofstream _logFile;
//     int _nextKitchenId;
//     ThreadPool _statusThread;
//     bool _running;

// public:
//     Reception(float cookingTimeMultiplier, int numCooksPerKitchen,
//         int regenerationTimeMs);
//     ~Reception();
//     void start();
//     void processOrder(const std::string &input);
//     void displayStatus();
//     KitchenInfo *getKitchenForPizza(const Pizza &pizza);
//     KitchenInfo *createKitchen();
//     void closeKitchen(int kitchenId);
//     void processKitchenMessages();
//     void log(const std::string &message);
//     void exit();
//     void toggleLock();
//     float getMultiplier() const;
//     int getRegenTime() const;
// };

// #endif /* !RECEPTION_HPP_ */
