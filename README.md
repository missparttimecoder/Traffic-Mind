#  TrafficMind
### Smart Traffic Management System

**TrafficMind** is a C++ based traffic management simulation developed as a Data Structures project. It demonstrates how different data structures and algorithms can be used to manage city traffic, find efficient routes, and prioritize emergency vehicles.

---

##  Project Overview

TrafficMind simulates a small city road network consisting of six locations. Users can explore routes, manage normal and emergency vehicles, and observe how traffic congestion affects road travel times.

###  Objectives

- Simulate traffic conditions on city roads.
- Find suitable routes between different locations.
- Manage normal vehicles using a queue.
- Give priority to emergency vehicles.
- Update road congestion and travel times.

---

##  City Locations

The project includes the following six locations:

| Code | Location |
|:---:|---|
| A | University |
| B | Main Chowk |
| C | City Center |
| D | Shopping Mall |
| E | General Hospital |
| F | Airport |

---

##  Data Structures & Algorithms

| Topic | Implementation | Purpose |
|---|---|---|
| Graph | Adjacency Matrix | Represents city roads and connections |
| BFS | Breadth First Search | Finds a route with the fewest edges |
| DFS | Depth First Search | Explores connected locations |
| Dijkstra | Shortest Path Algorithm | Finds the minimum travel-time route |
| Circular Queue | FIFO | Manages normal vehicles |
| Max Heap | Priority-based | Processes emergency vehicles according to priority |

---

##  Main Features

| Feature | Description |
|---|---|
| Route Finding | Find routes using BFS, DFS and Dijkstra |
| Normal Traffic | Add and process vehicles using Circular Queue |
| Emergency Priority | Give priority to emergency vehicles using Max Heap |
| Congestion Simulation | Simulate Low, Medium and High traffic |
| Dynamic Updates | Update traffic counts and road travel times |

---

##  How It Works

1. Select an operation from the main menu.
2. View city locations and connected roads.
3. Find routes using graph algorithms.
4. Add normal vehicles to the Circular Queue.
5. Add emergency vehicles to the Max Heap.
6. Process vehicles according to their respective rules.
7. Observe changes in road congestion and travel time.

---

##  Traffic Congestion System

TrafficMind uses the number of simulated vehicles on a road to determine its congestion level.

| Number of Vehicles | Congestion Level | Travel Time |
|:---:|:---:|:---:|
| 0–3 | Low | Base Travel Time |
| 4–7 | Medium | 1.5 × Base Time |
| 8 or more | High | 2 × Base Time |

---

##  Project Structure

```text
TrafficMind/
│
├── main.cpp
│
├── Graph.h
├── Graph.cpp
│
├── CircularQueue.h
├── CircularQueue.cpp
│
├── MaxHeap.h
└── MaxHeap.cpp
```

### File Details

| File | Description |
|---|---|
| `main.cpp` | Main menu and program execution |
| `Graph.h` | Graph class declaration |
| `Graph.cpp` | Graph algorithms and congestion management |
| `CircularQueue.h` | Circular Queue class declaration |
| `CircularQueue.cpp` | Normal vehicle queue implementation |
| `MaxHeap.h` | Max Heap class declaration |
| `MaxHeap.cpp` | Emergency vehicle priority implementation |

---

##  Technologies Used

- **Programming Language:** C++
- **Compiler:** GCC / MinGW
- **IDE:** Visual Studio / Visual Studio Code
- **Concepts:** Object-Oriented Programming and Data Structures

---


##  Project Limitations

TrafficMind is an educational, rule-based traffic simulation. It does not use real-time traffic data, GPS tracking, or machine learning. Traffic conditions are simulated through vehicle counts and predefined rules.

---

##  Team Members

| Member | Name | Roll Number |
|---|---|---|
| Member 1 | Noor-ul-Huda | 25F-0062 |
| Member 2 | Mahnoor  | 24F-0664 |

**Course:** Data Structures Lab  
**University:** FAST-NUCES

---

<p align="center">
  **TrafficMind – Smarter Routes, Better Traffic Management.**
</p>
