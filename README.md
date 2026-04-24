Graph-Based Route Finder

A C-based implementation of a navigation system developed for a Data Structures and Algorithms (DSA) college project. The program models cities as nodes and routes as weighted edges to solve pathfinding problems using fundamental graph algorithms.

Key Features
* **Dijkstra’s Algorithm**: Finds the shortest distance between two cities based on edge weights.
* **BFS (Breadth-First Search)**: Identifies the route with the minimum number of stops.
* **DFS (Depth-First Search)**: Lists all possible paths between cities while avoiding cycles.
* **Adjacency List**: Uses dynamic memory allocation for an efficient graph representation.
* **Traversal Visualization**: Step-by-step visual output of the search process.

Project Structure
* `graph.h`: Header file with structure definitions and function prototypes.
* `graph.c`: Implementation of the core graph logic and algorithms.
* `main.c`: The driver program for user input and analysis.

How to Run
1.  **Compile**:
    ```bash
    gcc main.c graph.c -o route_finder
    ```
2.  **Execute**:
    ```bash
    ./route_finder
    ```

Usage
Follow the on-screen prompts to:
1.  Input source and destination cities with their respective distances.
2.  Enter 'done' to finish inputting the map.
3.  Specify a start and end point to analyze routes.
