# 🗺️ GPS-Based City Navigation System 

> **Design and Analysis of Algorithms (DAA) Mini Project**

## 📌 Overview
The **GPS-Based City Navigation System** is a C-based application designed to streamline travel planning by identifying the most efficient path from a starting location to all other destinations within a city network. 

Leveraging **Dijkstra’s Algorithm**, a fundamental greedy method technique, the system mathematically evaluates intermediate connections to minimize total travel distance, bypassing longer direct roads in favor of faster connecting routes.

## ✨ Key Features
* **Optimal Route Calculation:** Accurately calculates the absolute shortest travel distance from a starting city to all other nodes in the network.
* **Dynamic Network Mapping:** Allows users to build custom road networks at runtime by inputting the number of cities and their specific distances via an Adjacency Matrix.
* **Step-by-Step Path Reconstruction:** Utilizes a Parent Array to mathematically trace and display the exact sequence of cities required to reach the destination (e.g., `City 0 -> City 1 -> City 2`).
* **Error Handling & Disconnected Routes:** Validates inputs and accurately handles non-existent routes by recognizing when a city is completely isolated or unreachable.

## ⚙️ Tech Stack & Algorithm
* **Language:** C Programming
* **Algorithm:** Dijkstra’s Algorithm (Single-Source Shortest Path)
* **Algorithmic Paradigm:** Greedy Method
* **Time Complexity:** $O(V^2)$ (using Adjacency Matrix)
* **Data Structures:** 2D Arrays (Adjacency Matrix), 1D Arrays (Distance, Parent tracking, Visited set)

## 🚀 How to Run Locally

**1. Clone the repository**
```bash
git clone [https://github.com/santhya27/DAA_GPS_Project.git](https://github.com/santhya27/DAA_GPS_Project.git)
cd DAA_GPS_Project
