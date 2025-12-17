# Beam-Guided Energy-Aware Ant Colony Optimization (C++)

**Author:** Paras Bansal  
**GitHub:** https://github.com/iparasbansal  
**Contact:** parasb736@gmail.com  
**Date:** December 2025

---

## 🚀 Project Overview
This project implements a **Beam-guided Ant Colony Optimization (Beam-ACO)** algorithm for solving **energy-efficient routing problems on graphs**.  
Locations are modeled as nodes in a 2D plane, and the cost of traveling between nodes is computed using a **physics-inspired energy consumption model**, rather than simple Euclidean distance.

The repository presents the optimization logic as an **algorithmic engine**, not a user-facing application.

---

## 🧠 Key Concepts
- **Graph-based modeling**: Nodes represent locations; edges represent possible movements
- **Ant Colony Optimization (ACO)**: A bio-inspired metaheuristic for NP-hard routing problems
- **Beam Search enhancement**: Only the top-K solutions per iteration influence pheromone updates
- **Energy-aware cost function**: Incorporates friction, aerodynamic drag, velocity, and efficiency
- **Stochastic optimization**: Trades strict optimality for scalability and solution quality

---

## ⚙️ Algorithm Details

### Graph Construction
- Nodes are defined by `(x, y)` coordinates
- The graph is fully connected
- Edge weights represent **energy required to travel between nodes**

### Energy Model
Energy consumption is calculated using:
- Rolling resistance force
- Aerodynamic drag force
- Travel time based on constant velocity
- System efficiency factor

This makes the optimization **physically realistic**, not purely geometric.

### Ant Colony Optimization
- Each ant constructs a path probabilistically using:
  - Pheromone strength (τ)
  - Heuristic desirability (1 / energy)
- Pheromone evaporation prevents premature convergence
- Better solutions reinforce their traversed edges

### Beam Search Integration
- After each iteration:
  - All ant solutions are ranked by total energy
  - Only the **top-K (beam width)** solutions update pheromones
- This focuses exploration while maintaining diversity

---

## 📊 Output
The program prints:
- **Best total energy cost**
- **Optimized path (node order)**

Example:
```
Best Energy Cost: 5740.32
Best Path: 3 5 7 6 4 2 1 0
```

Due to the stochastic nature of ACO, results may vary across runs.

---

## 🛠️ Build & Run

### Compile
```bash
g++ -std=c++17 src/*.cpp -o aco
```

### Run
```bash
./aco
```

---

## 📁 Project Structure
```
aco-project/
├── src/
│   ├── graph.h
│   ├── graph.cpp
│   ├── aco.h
│   ├── aco.cpp
│   └── main.cpp
└── data/
    └── nodes.txt
```

---

## 🧮 Complexity Analysis
Let:
- `n` = number of nodes  
- `m` = number of ants  
- `I` = number of iterations  

**Time Complexity**
```
O(I × m × n²)
```

**Space Complexity**
```
O(n²)
```

---

## ❌ What This Project Is Not
- Not a web or mobile application
- Not a machine learning or AI model
- Not real-time
- No external APIs or UI

This is an **offline optimization simulation** focused on algorithm design.

---

## 🎯 Applications
- Energy-efficient routing
- Mobile agent path planning
- Logistics and delivery optimization
- Swarm intelligence research
- Algorithmic system design

---

## 🔮 Future Work
- Baseline comparison (Greedy vs Beam-ACO)
- Convergence logging and visualization
- Time-window or constraint handling
- Parallel ant construction
- Integration into larger systems

---

## 📌 Summary
Implemented a **Beam-guided, energy-aware Ant Colony Optimization system in C++** for graph-based routing, combining heuristic search, physics-based cost modeling, and metaheuristic optimization.
