#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

// Represents an edge (a route) in the adjacency list
struct AdjListNode {
    int dest_vertex;        // The index of the city this route connects to
    int weight;             // The distance/cost of this route
    struct AdjListNode* next;
};

// Represents an adjacency list for a single city
struct AdjList {
    struct AdjListNode* head; // Pointer to the first route from this city
};

// Represents the entire graph (the map)
struct Graph {
    int max_vertices;       // Maximum number of cities the graph can hold (dynamically grows)
    int num_vertices;       // Current number of cities in the graph
    char** city_names;      // Array to store city names (maps index to name)
    struct AdjList* array;  // Array of adjacency lists (one for each city)
};

// --- Core Graph Functions ---

/**
 * @brief Creates and initializes a graph with a starting capacity.
 * @param initial_max_vertices The starting maximum number of cities.
 * @return A pointer to the newly created graph, or NULL on allocation failure.
 */
struct Graph* create_graph(int initial_max_vertices);

/**
 * @brief Frees all memory associated with the graph, preventing leaks.
 * @param graph The graph to free.
 */
void free_graph(struct Graph* graph);

/**
 * @brief Adds a new route (edge) between two cities.
 * This creates an undirected edge (A -> B and B -> A).
 * @param graph The graph.
 * @param src_name The name of the source city.
 * @param dest_name The name of the destination city.
 * @param weight The distance/cost of the route.
 */
void add_edge(struct Graph* graph, const char* src_name, const char* dest_name, int weight);

/**
 * @brief Checks if a city with the given name exists in the graph.
 * @param graph The graph.
 * @param city_name The name of the city to check.
 * @return The index of the city if found, or -1 otherwise.
 */
int get_vertex_index(struct Graph* graph, const char* city_name);


// --- Path Finding Functions (F2, F3, F4, F6) ---

/**
 * @brief Finds and prints the shortest path from a source city to a destination city
 * using Breadth-First Search (BFS) based on the minimum number of stops (edges). (F3)
 * @param graph The graph.
 * @param src_name The name of the starting city.
 * @param dest_name The name of the destination city.
 */
void find_shortest_path_min_stops(struct Graph* graph, const char* src_name, const char* dest_name);

/**
 * @brief Finds and prints the shortest path from a source city to a destination city
 * using Dijkstra's algorithm based on the minimum total distance (weight). (F3)
 * @param graph The graph.
 * @param src_name The name of the starting city.
 * @param dest_name The name of the destination city.
 */
void find_shortest_path_min_distance(struct Graph* graph, const char* src_name, const char* dest_name);

/**
 * @brief Finds and prints ALL possible paths from a source to a destination
 * using Depth-First Search (DFS), avoiding cycles. (F4)
 * @param graph The graph.
 * @param src_name The name of the starting city.
 * @param dest_name The name of the destination city.
 */
void find_all_paths(struct Graph* graph, const char* src_name, const char* dest_name);

/**
 * @brief Finds and prints the shortest path from a source city to a destination city
 * using Breadth-First Search (BFS) while visualizing the traversal process. (F6)
 * @param graph The graph.
 * @param src_name The name of the starting city.
 * @param dest_name The name of the destination city.
 */
void find_shortest_path_min_stops_visual(struct Graph* graph, const char* src_name, const char* dest_name);

#endif // GRAPH_H