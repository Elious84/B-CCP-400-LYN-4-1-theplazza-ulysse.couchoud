# PLAZZA - Documentation Technique
## Simulation de Pizzeria Multi-Processus

---

## 📖 Table des Matières

1. [Vue d'ensemble](#vue-densemble)
2. [Architecture du Système](#architecture-du-système)
3. [Composants Principaux](#composants-principaux)
4. [Communication Inter-Processus](#communication-inter-processus)
5. [Gestion des Threads](#gestion-des-threads)
6. [Guide d'Utilisation](#guide-dutilisation)
7. [API et Interfaces](#api-et-interfaces)
8. [Exemples d'Utilisation](#exemples-dutilisation)
9. [Dépannage](#dépannage)

---

## 🎯 Vue d'ensemble

PLAZZA est une simulation complète d'une pizzeria utilisant une architecture multi-processus et multi-threads. Le système gère automatiquement la réception des commandes, la répartition de charge entre cuisines, et la coordination des cuisiniers.

### Caractéristiques Principales

- **Architecture Multi-Processus** : Chaque cuisine fonctionne dans un processus séparé
- **Gestion Multi-Threads** : Les cuisiniers sont représentés par des threads
- **Load Balancing** : Répartition intelligente des commandes
- **IPC Robuste** : Communication via Unix Domain Sockets
- **Gestion des Stocks** : Système automatique de réapprovisionnement
- **Interface Interactive** : Shell de commande en temps réel

---

## 🏗️ Architecture du Système

```
┌─────────────────────────────────────────────────┐
│                   RECEPTION                     │
│              (Processus Principal)              │
├─────────────────────────────────────────────────┤
│ • Parsing des commandes                         │
│ • Load balancing                                │
│ • Gestion du cycle de vie des cuisines          │
│ • Interface utilisateur                         │
└─────────────┬───────────────┬───────────────────┘
              │               │
    ┌─────────▼─────────┐   ┌─▼─────────────────┐
    │     CUISINE 1     │   │     CUISINE N     │
    │   (Processus)     │   │   (Processus)     │
    ├───────────────────┤   ├───────────────────┤
    │ ┌───┐ ┌───┐ ┌───┐ │   │ ┌───┐ ┌───┐ ┌───┐ │
    │ │C1 │ │C2 │ │C3 │ │   │ │C1 │ │C2 │ │C3 │ │
    │ └───┘ └───┘ └───┘ │   │ └───┘ └───┘ └───┘ │
    │   (Threads)       │   │   (Threads)       │
    └───────────────────┘   └───────────────────┘
```

---

## 🔧 Composants Principaux

### 1. Reception (Processus Principal)

**Fichiers** : `Reception.hpp`, `Reception.cpp`

**Responsabilités** :
- Parsing et validation des commandes
- Création et gestion des processus cuisines
- Répartition des pizzas selon la charge
- Nettoyage automatique des processus terminés

**Fonctionnalités Clés** :
```cpp
class Reception {
    void run();                          // Boucle principale interactive
    void handleOrder(const string&);     // Traitement des commandes
    void createKitchen();               // Création d'une nouvelle cuisine
    KitchenInfo* findBestKitchen();     // Algorithme de load balancing
    void cleanKitchen();                // Nettoyage des processus morts
};
```

### 2. Kitchen (Processus Cuisine)

**Fichiers** : `Kitchen.hpp`, `Kitchen.cpp`

**Responsabilités** :
- Gestion du pool de threads (cuisiniers)
- Traitement de la queue de pizzas
- Gestion du stock d'ingrédients
- Communication IPC avec la réception

**Caractéristiques** :
- **Capacité** : Maximum 2 × N pizzas (N = nombre de cuisiniers)
- **Auto-fermeture** : Fermeture après 5 secondes d'inactivité
- **Restockage** : Réapprovisionnement automatique des ingrédients

```cpp
class Kitchen {
    void run();                    // Boucle principale de la cuisine
    void processPizzaQueue();      // Traitement des commandes
    void restockIngredients();     // Système de réapprovisionnement
    void checkInactivity();        // Vérification d'inactivité
};
```

### 3. Cook (Cuisinier)

**Fichiers** : `Cook.hpp`, `Cook.cpp`

**Responsabilités** :
- Cuisson individuelle des pizzas
- Vérification et consommation des ingrédients
- Notification de fin de cuisson

**Cycle de Vie** :
1. Vérification de la disponibilité des ingrédients
2. Consommation des ingrédients nécessaires
3. Simulation du temps de cuisson
4. Notification de la pizza terminée

### 4. Pizza (Modèle de Données)

**Fichiers** : `Pizza.hpp`, `Pizza.cpp`

**Types Supportés** :
- **Margarita** : Pâte, tomate, gruyère (1s × multiplicateur)
- **Regina** : Pâte, tomate, gruyère, jambon, champignons (2s × multiplicateur)
- **Americana** : Pâte, tomate, gruyère, steak (2s × multiplicateur)
- **Fantasia** : Pâte, tomate, aubergine, chèvre, amour du chef (4s × multiplicateur)

**Sérialisation** :
```cpp
class Pizza : public Serializable<Pizza> {
    string pack() const override;           // Sérialisation
    void unpack(const string&) override;    // Désérialisation
};
```

---

## 📡 Communication Inter-Processus

### Unix Domain Sockets

**Fichiers** : `IPC.hpp`, `IPC.cpp`

**Avantages** :
- Performance élevée (pas de réseau)
- Sécurité (système de fichiers local)
- Fiabilité (protocole TCP-like)

**Protocole de Message** :
```cpp
enum class MessageType {
    PIZZA_ORDER = 1,      // Commande de pizza
    PIZZA_READY = 2,      // Pizza terminée
    STATUS_REQUEST = 3,   // Demande de statut
    STATUS_RESPONSE = 4,  // Réponse de statut
    SHUTDOWN = 5          // Arrêt
};
```

**Exemple d'Utilisation** :
```cpp
// Envoi d'une commande
Message pizzaMsg(MessageType::PIZZA_ORDER, pizza->pack());
kitchen->ipc->send(pizzaMsg.pack());

// Réception d'une réponse
string response = kitchen->ipc->receive();
Message msg;
msg.unpack(response);
```

---

## 🧵 Gestion des Threads

### ThreadPool

**Fichiers** : `ThreadPool.hpp`, `ThreadPool.cpp`

**Fonctionnalités** :
- Pool de threads pré-alloués
- Queue de tâches thread-safe
- Gestion automatique du cycle de vie

**Architecture** :
```cpp
class ThreadPool {
    template<typename F>
    void enqueue(F&& f);        // Ajout de tâche
    
    size_t getActiveThreads();  // Threads actifs
    size_t getQueueSize();      // Taille de la queue
    void stop();               // Arrêt du pool
};
```

### Synchronisation

**Primitives Utilisées** :
- `std::mutex` : Protection des sections critiques
- `std::atomic` : Variables atomiques pour les états
- `std::condition_variable` : Signalisation entre threads

---

## 📚 Guide d'Utilisation

### 1. Compilation

```bash
# Compilation via Makefile
make

# Nettoyage
make clean
make fclean

# Recompilation complète
make re
```

### 2. Lancement du Programme

```bash
./plazza <multiplicateur_temps> <cuisiniers_par_cuisine> <temps_restock_ms>
```

**Paramètres** :
- `multiplicateur_temps` : Facteur de multiplication du temps de cuisson (0.1 à 10.0)
- `cuisiniers_par_cuisine` : Nombre de cuisiniers par cuisine (1-10)
- `temps_restock_ms` : Temps de réapprovisionnement en millisecondes

**Exemple** :
```bash
./plazza 2.0 5 2000
```

### 3. Commandes Disponibles

#### Commande de Pizza
```
<type> <taille> x<quantité>[; <type> <taille> x<quantité>]*
```

**Types** : `regina`, `margarita`, `americana`, `fantasia`  
**Tailles** : `S`, `M`, `L`, `XL`, `XXL`  
**Quantité** : `x1` à `x99`

**Exemples** :
```bash
regina XXL x2
margarita S x1; fantasia M x3
americana L x5; regina XL x2; margarita XXL x1
```

#### Commandes Système
```bash
status    # Affiche l'état des cuisines
exit      # Quitte le programme
quit      # Quitte le programme
```

---

## 🔌 API et Interfaces

### Interface IPC

```cpp
class IPC {
public:
    void createSocket();                    // Création socket
    void bindSocket(const string& path);    // Liaison serveur
    void connectSocket(const string& path); // Connexion client
    
    void send(const string& message);       // Envoi message
    string receive();                       // Réception message
    
    // Surcharge d'opérateurs
    IPC& operator<<(const string& message);
    IPC& operator>>(string& message);
};
```

### Interface Serialization

```cpp
template<typename T>
class Serializable {
public:
    virtual string pack() const = 0;        // Sérialisation
    virtual void unpack(const string&) = 0; // Désérialisation
};
```

### Interface Process

```cpp
class Process {
public:
    pid_t fork();           // Création processus
    void wait();           // Attente terminaison
    void kill(int signal); // Envoi signal
    bool isAlive() const;  // Test de vie
};
```

---

## 💡 Exemples d'Utilisation

### Session Complète

```bash
$ ./plazza 1.0 3 1000
PLAZZA Reception started!
Commands: <pizza_order> | status | exit
Order format: <type> <size> x<quantity>[; <type> <size> x<quantity>]*
Example: regina XXL x2; fantasia M x3

> regina M x2
Reception: received 2 pizza(s)
No available kitchen, creating new one...
Created kitchen 1 with PID 12345
Sent pizza regina M to kitchen 1
Sent pizza regina M to kitchen 1
Kitchen 1: Cook 0 started cooking regina M
Kitchen 1: Cook 1 started cooking regina M

> status
=== KITCHEN STATUS ===
Number of active kitchens: 1
Kitchen 1: PID 12345 - Load: 2/6 (33%)
=====================

> margarita S x5; fantasia XXL x3
Reception: received 8 pizza(s)
Sent pizza margarita S to kitchen 1
Sent pizza margarita S to kitchen 1
...
[RECEPTION] Order ready: regina M
[RECEPTION] Order ready: regina M

> exit
Reception shutting down...
```

### Gestion de Charge

```bash
# Commande importante qui déclenche plusieurs cuisines
> regina XXL x20; margarita S x15; fantasia L x10

Reception: received 45 pizza(s)
No available kitchen, creating new one...
Created kitchen 1 with PID 12345
Created kitchen 2 with PID 12346
Created kitchen 3 with PID 12347
Sent pizza regina XXL to kitchen 1
Sent pizza regina XXL to kitchen 2
Sent pizza regina XXL to kitchen 3
...
```

---

## 🔍 Dépannage

### Problèmes Courants

#### 1. Erreur de Socket
```
Failed to create Unix domain socket: Address already in use
```
**Solution** : Les fichiers socket temporaires n'ont pas été nettoyés
```bash
rm -f /tmp/plazza_kitchen_*.sock
```

#### 2. Processus Zombie
```
Reception: Kitchen process with PID 12345 has finished.
```
**Solution** : Normale - le système nettoie automatiquement

#### 3. Cuisine Inactive
```
Kitchen 1 closing due to inactivity (5+ seconds)
```
**Solution** : Comportement normal - les cuisines se ferment automatiquement

### Messages de Debug

#### Verbose Mode
Pour plus d'informations, surveillez ces messages :
- `Kitchen X: Cook Y started cooking Z` : Début de cuisson
- `Kitchen X: Cook Y finished cooking Z` : Fin de cuisson
- `Reception: Removing dead kitchen X` : Nettoyage automatique

#### Vérification d'État
```bash
# Vérifier les processus actifs
ps aux | grep plazza

# Vérifier les sockets temporaires
ls -la /tmp/plazza_kitchen_*.sock
```

### Limites et Contraintes

- **Capacité Maximum** : 2N pizzas par cuisine (N = nombre de cuisiniers)
- **Timeout** : Fermeture automatique après 5 secondes d'inactivité
- **Stock Initial** : 5 unités de chaque ingrédient par cuisine
- **Quantité Maximum** : 99 pizzas par type dans une commande

---

## 📊 Métriques et Performance

### Optimisations Implémentées

1. **Load Balancing** : Répartition basée sur la charge actuelle
2. **Thread Pool** : Réutilisation des threads pour éviter la création/destruction
3. **Socket Non-Bloquant** : Évite les blocages lors des communications
4. **Nettoyage Automatique** : Suppression proactive des processus terminés

### Surveillance

```cpp
// Métriques disponibles via la commande 'status'
- Nombre de cuisines actives
- Charge par cuisine (pizzas en cours + en attente)
- Pourcentage d'utilisation
- PID des processus cuisines
```
