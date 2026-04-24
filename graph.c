#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h> // For INT_MAX

// --- Private Helper Function Declarations ---
static int get_or_add_vertex(struct Graph* graph, const char* city_name);
static struct AdjListNode* new_adj_list_node(int dest, int weight);
static void print_path_recursive(int parent[], int dest_index, char** city_names);
static int get_min_distance_vertex(int dist[], bool spt_set[], int num_vertices);
static void dfs_all_paths_util(int u, int d, bool visited[], int path[], int path_index, struct Graph* graph, int* path_count);
static void print_path_dfs(int path[], int path_index, char** city_names);


// --- Public Function Definitions ---

/**
 * @brief Creates and initializes a graph.
 */
struct Graph* create_graph(int initial_max_vertices) {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    if (graph == NULL) {
        perror("Failed to allocate graph struct");
        return NULL;
    }
    graph->max_vertices = initial_max_vertices;
    graph->num_vertices = 0;
    
    // Allocate initial arrays
    graph->city_names = (char**)malloc(initial_max_vertices * sizeof(char*));
    graph->array = (struct AdjList*)malloc(initial_max_vertices * sizeof(struct AdjList));
    
    if (graph->city_names == NULL || graph->array == NULL) {
        perror("Failed to allocate initial memory for arrays");
        free(graph->city_names); 
        free(graph->array);
        free(graph);
        return NULL;
    }

    // Initialize adjacency list heads and city names
    for (int i = 0; i < initial_max_vertices; i++) {
        graph->array[i].head = NULL;
        graph->city_names[i] = NULL;
    }
    return graph;
}

/**
 * @brief Frees all memory associated with the graph.
 */
void free_graph(struct Graph* graph) {
    if (graph == NULL) return;
    for (int i = 0; i < graph->num_vertices; i++) {
        // Free adjacency list nodes
        struct AdjListNode* current = graph->array[i].head;
        while (current != NULL) {
            struct AdjListNode* temp = current;
            current = current->next;
            free(temp);
        }
        // Free the strdup'd city name
        free(graph->city_names[i]); 
    }
    free(graph->city_names);
    free(graph->array);
    free(graph);
}

/**
 * @brief Adds a new route (edge) between two cities. (Handles F5)
 */
void add_edge(struct Graph* graph, const char* src_name, const char* dest_name, int weight) {
    int src_index = get_or_add_vertex(graph, src_name);
    int dest_index = get_or_add_vertex(graph, dest_name);
    
    if (src_index == -1 || dest_index == -1) {
        fprintf(stderr, "Error: Edge addition failed due to inability to add city.\n");
        return;
    }

    // Undirected graph: Add an edge from src to dest
    struct AdjListNode* new_node_src = new_adj_list_node(dest_index, weight);
    if (new_node_src == NULL) return; 
    new_node_src->next = graph->array[src_index].head;
    graph->array[src_index].head = new_node_src;

    // Add an edge from dest to src
    struct AdjListNode* new_node_dest = new_adj_list_node(src_index, weight);
    if (new_node_dest == NULL) { 
        fprintf(stderr, "Warning: Failed to create reverse edge for %s-%s.\n", src_name, dest_name);
        return;
    } 
    new_node_dest->next = graph->array[dest_index].head;
    graph->array[dest_index].head = new_node_dest;
}

/**
 * @brief Checks if a city with the given name exists in the graph.
 */
int get_vertex_index(struct Graph* graph, const char* city_name) {
    for (int i = 0; i < graph->num_vertices; i++) {
        if (strcmp(graph->city_names[i], city_name) == 0) {
            return i;
        }
    }
    return -1;
}

// --- F3: Shortest Path by Minimum Stops (BFS) ---

/**
 * @brief Finds the shortest path by minimum stops using BFS.
 */
void find_shortest_path_min_stops(struct Graph* graph, const char* src_name, const char* dest_name) {
    int src_index = get_vertex_index(graph, src_name);
    int dest_index = get_vertex_index(graph, dest_name);

    if (src_index == -1 || dest_index == -1) {
        printf("Error: Source or Destination city '%s' or '%s' not found.\n", src_name, dest_name);
        return;
    }
    
    int V = graph->num_vertices;
    int* dist = (int*)malloc(V * sizeof(int)); 
    int* parent = (int*)malloc(V * sizeof(int)); 
    int* queue = (int*)malloc(V * sizeof(int)); 
    int front = 0, rear = 0;

    if (dist == NULL || parent == NULL || queue == NULL) {
        perror("Failed to allocate memory for BFS");
        free(dist); free(parent); free(queue);
        return;
    }

    for (int i = 0; i < V; i++) {
        dist[i] = -1;
        parent[i] = -1;
    }
    dist[src_index] = 0;
    queue[rear++] = src_index; 

    int path_found = 0;

    while (front < rear) {
        int u = queue[front++]; 

        if (u == dest_index) {
            path_found = 1;
            break; 
        }

        struct AdjListNode* current = graph->array[u].head;
        while (current != NULL) {
            int v = current->dest_vertex;
            if (dist[v] == -1) { 
                dist[v] = dist[u] + 1; 
                parent[v] = u;
                queue[rear++] = v; 
            }
            current = current->next;
        }
    }

    printf("Shortest Path from %s to %s (Min Stops: %d):\n", src_name, dest_name, (path_found ? dist[dest_index] : -1));
    if (path_found) {
        print_path_recursive(parent, dest_index, graph->city_names);
        printf("\n");
    } else {
        printf("No path found.\n");
    }
    free(dist); free(parent); free(queue);
}

// --- F3: Shortest Path by Minimum Distance (Dijkstra's) ---

/**
 * @brief Finds the shortest path by minimum distance using Dijkstra's Algorithm.
 */
void find_shortest_path_min_distance(struct Graph* graph, const char* src_name, const char* dest_name) {
    int src_index = get_vertex_index(graph, src_name);
    int dest_index = get_vertex_index(graph, dest_name);

    if (src_index == -1 || dest_index == -1) {
        printf("Error: Source or Destination city '%s' or '%s' not found.\n", src_name, dest_name);
        return;
    }
    
    int V = graph->num_vertices;
    int* dist = (int*)malloc(V * sizeof(int));
    bool* spt_set = (bool*)malloc(V * sizeof(bool));
    int* parent = (int*)malloc(V * sizeof(int));

    if (dist == NULL || spt_set == NULL || parent == NULL) {
        perror("Failed to allocate memory for Dijkstra's");
        free(dist); free(spt_set); free(parent);
        return;
    }

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX; 
        spt_set[i] = false; 
        parent[i] = -1;
    }
    dist[src_index] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = get_min_distance_vertex(dist, spt_set, V);
        
        if (u == -1) break; 
        if (u == dest_index) break;
        
        spt_set[u] = true;
        
        struct AdjListNode* current = graph->array[u].head;
        while (current != NULL) {
            int v = current->dest_vertex;
            int weight = current->weight;
            
            if (!spt_set[v] && dist[u] != INT_MAX && (long)dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
            }
            current = current->next;
        }
    }

    printf("Shortest Path from %s to %s (Distance: %d):\n", src_name, dest_name, dist[dest_index]);
    if (dist[dest_index] == INT_MAX) {
        printf("No path found.\n");
    } else {
        print_path_recursive(parent, dest_index, graph->city_names);
        printf("\n");
    }
    free(dist); free(spt_set); free(parent);
}

// --- F4: Find All Paths (DFS) ---

/**
 * @brief Finds and prints ALL possible paths using DFS.
 */
void find_all_paths(struct Graph* graph, const char* src_name, const char* dest_name) {
    int src_index = get_vertex_index(graph, src_name);
    int dest_index = get_vertex_index(graph, dest_name);

    if (src_index == -1 || dest_index == -1) {
        printf("Error: Source or Destination city not found.\n");
        return;
    }

    printf("\nAll Paths from %s to %s:\n", src_name, dest_name);

    bool* visited = (bool*)calloc(graph->num_vertices, sizeof(bool));
    int* path = (int*)malloc(graph->num_vertices * sizeof(int));
    int path_count = 0;

    if (visited == NULL || path == NULL) {
        perror("Failed to allocate memory for DFS");
        free(visited); free(path);
        return;
    }

    dfs_all_paths_util(src_index, dest_index, visited, path, 0, graph, &path_count);

    if (path_count == 0) {
        printf("No paths found.\n");
    } else {
        printf("Total paths found: %d\n", path_count);
    }

    free(visited);
    free(path);
}

// --- F6: BFS with Visualization ---

/**
 * @brief Finds the shortest path by minimum stops using BFS and visualizes steps.
 */
void find_shortest_path_min_stops_visual(struct Graph* graph, const char* src_name, const char* dest_name) {
    int src_index = get_vertex_index(graph, src_name);
    int dest_index = get_vertex_index(graph, dest_name);

    if (src_index == -1 || dest_index == -1) {
        printf("Error: Source or Destination city '%s' or '%s' not found.\n", src_name, dest_name);
        return;
    }
    
    int V = graph->num_vertices;
    int* dist = (int*)malloc(V * sizeof(int)); 
    int* parent = (int*)malloc(V * sizeof(int)); 
    int* queue = (int*)malloc(V * sizeof(int)); 
    int front = 0, rear = 0;

    if (dist == NULL || parent == NULL || queue == NULL) {
        perror("Failed to allocate memory for BFS");
        free(dist); free(parent); free(queue);
        return;
    }

    // Initialization
    for (int i = 0; i < V; i++) {
        dist[i] = -1; // -1 means unvisited
        parent[i] = -1;
    }
    dist[src_index] = 0;
    queue[rear++] = src_index; 

    int path_found = 0;
    int step = 0;

    printf("\nShortest Path Traversal Visualization (BFS):\n");
    printf("Start: %s\n", src_name);

    while (front < rear) {
        int u = queue[front++]; // Dequeue
        
        printf("\nStep %d: Dequeuing **%s** (Stops from start: %d)\n", ++step, graph->city_names[u], dist[u]);

        if (u == dest_index) {
            path_found = 1;
            printf("--> **Destination %s reached!**\n", dest_name);
            break; 
        }

        struct AdjListNode* current = graph->array[u].head;
        printf("   - Neighbors: ");
        int neighbor_count = 0;
        while (current != NULL) {
            int v = current->dest_vertex;
            if (dist[v] == -1) { // If not visited
                dist[v] = dist[u] + 1; 
                parent[v] = u;
                queue[rear++] = v; // Enqueue
                printf("%s (ENQUEUED) ", graph->city_names[v]);
                neighbor_count++;
            } else {
                printf("%s (Visited) ", graph->city_names[v]);
            }
            current = current->next;
        }
        if (neighbor_count == 0 && graph->array[u].head != NULL) printf("(None unvisited) ");
        if (graph->array[u].head == NULL) printf("None");
        printf("\n");
    }

    printf("\nFinal Shortest Path from %s to %s (Min Stops: %d):\n", src_name, dest_name, (path_found ? dist[dest_index] : -1));
    if (path_found) {
        print_path_recursive(parent, dest_index, graph->city_names);
        printf("\n");
    } else {
        printf("No path found.\n");
    }
    free(dist); free(parent); free(queue);
}


// --- Private Helper Function Definitions ---

/**
 * @brief Finds index of city, or adds it, dynamically resizing the graph if needed. (F5)
 */
static int get_or_add_vertex(struct Graph* graph, const char* city_name) {
    // 1. Check if city already exists
    int existing_index = get_vertex_index(graph, city_name);
    if (existing_index != -1) {
        return existing_index;
    }

    // 2. Dynamic Resizing
    if (graph->num_vertices >= graph->max_vertices) {
        int old_max = graph->max_vertices;
        int new_max = old_max * 2;
        
        char** new_city_names = realloc(graph->city_names, new_max * sizeof(char*));
        if (new_city_names == NULL) {
            perror("Failed to reallocate city names");
            return -1;
        }
        graph->city_names = new_city_names;

        struct AdjList* new_array = realloc(graph->array, new_max * sizeof(struct AdjList));
        if (new_array == NULL) {
            perror("Failed to reallocate adjacency list array");
            return -1; 
        }
        graph->array = new_array;
        
        for (int i = old_max; i < new_max; i++) {
            graph->array[i].head = NULL;
            graph->city_names[i] = NULL; 
        }

        graph->max_vertices = new_max;
        printf("[INFO] Graph capacity dynamically increased from %d to %d.\n", old_max, new_max);
    }
    
    // 3. Add the new vertex
    int new_index = graph->num_vertices;
    graph->city_names[new_index] = strdup(city_name); 
    if(graph->city_names[new_index] == NULL) {
        perror("Failed to copy city name (strdup)");
        return -1;
    }
    graph->array[new_index].head = NULL;
    graph->num_vertices++;
    
    return new_index;
}

static struct AdjListNode* new_adj_list_node(int dest, int weight) {
    struct AdjListNode* new_node = (struct AdjListNode*)malloc(sizeof(struct AdjListNode));
    if (new_node == NULL) {
        perror("Failed to allocate adjacency list node");
        return NULL;
    }
    new_node->dest_vertex = dest;
    new_node->weight = weight;
    new_node->next = NULL;
    return new_node;
}

/**
 * @brief Prints the path recursively given the parent array (used by BFS and Dijkstra).
 */
static void print_path_recursive(int parent[], int dest_index, char** city_names) {
    if (parent[dest_index] == -1) {
        printf("%s", city_names[dest_index]);
        return;
    }
    print_path_recursive(parent, parent[dest_index], city_names);
    printf(" -> %s", city_names[dest_index]);
}

/**
 * @brief Finds the vertex with the minimum distance value for Dijkstra's.
 */
static int get_min_distance_vertex(int dist[], bool spt_set[], int num_vertices) {
    int min = INT_MAX;
    int min_index = -1;
    for (int v = 0; v < num_vertices; v++) {
        if (spt_set[v] == false && dist[v] < min) { 
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

/**
 * @brief Utility function for DFS to find all paths.
 */
static void dfs_all_paths_util(int u, int d, bool visited[], int path[], int path_index, struct Graph* graph, int* path_count) {
    visited[u] = true;
    path[path_index] = u;
    path_index++;

    if (u == d) {
        (*path_count)++;
        print_path_dfs(path, path_index, graph->city_names);
    } else { 
        struct AdjListNode* current = graph->array[u].head;
        while (current != NULL) {
            int v = current->dest_vertex;
            if (!visited[v]) {
                dfs_all_paths_util(v, d, visited, path, path_index, graph, path_count);
            }
            current = current->next;
        }
    }

    path_index--;
    visited[u] = false;
}

/**
 * @brief Helper to print the path array (used by All Paths DFS).
 */
static void print_path_dfs(int path[], int path_index, char** city_names) {
    for (int i = 0; i < path_index; i++) {
        printf("%s", city_names[path[i]]);
        if (i < path_index - 1) {
            printf(" -> ");
        }
    }
    printf("\n");
}