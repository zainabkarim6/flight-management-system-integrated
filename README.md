# Flight Management System

A modular, console-based Flight Management System built in C++ without external STL containers. It features a pointer-based Binary Search Tree for flight record management and range queries, an array-based Max-Heap priority queue for runway departures with complex tie-breaking rules, and an adjacency matrix-based graph utilizing BFS and DFS for route analysis. Core components synchronize via shared memory pointers, supported by text file persistence and built-in timing diagnostics.

---

## Key Features

* **Flight Records (BST):** Pointer-based Binary Search Tree handling insertions, searches, cancellations, inorder displays, ID range queries, and destination counts with duplicate rejection[cite: 2].
* **Runway Priority Queue (Max-Heap):** Array-based heap managing departure order using multi-level tie-breaking (Priority Score, Departure Time, Flight ID), emergency overrides, and delay updates[cite: 4].
* **Airport Network (Graph):** Weighted adjacency matrix graph providing route distance mapping, reachable airport queries via BFS, and fewest-stops/all-possible routes via BFS and DFS[cite: 1].
* **System Integration & Persistence:** Synchronized shared memory pointers between the BST and runway queue, text-based file persistence (flights.txt, routes.txt), and runtime performance testing[cite: 3, 4].

---

## Project Structure

* `FlightBST.h` — Binary Search Tree class, Flight data structure, and record persistence logic[cite: 2].
* `RunwayQueue.h` — Array-based Max-Heap priority queue for runway management[cite: 4].
* `AirportGraph.h` — Adjacency matrix graph implementing BFS and DFS route algorithms[cite: 1].
* `main.cpp` — Interactive menu system, startup file loaders, and performance timing diagnostics[cite: 3].
* `flights.txt` / `routes.txt` — Plain text data storage files.

---

## Getting Started

Compile and run all source files together using any standard C++ compiler (g++, Clang, or MSVC):

```bash
g++ main.cpp -o FlightSystem
./FlightSystem
