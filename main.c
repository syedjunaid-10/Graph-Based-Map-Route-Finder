#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"

// Helper to clear stdin buffer after scanf
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Main function to read routes from the user
void input_routes(struct Graph* map_graph) {
    char src[50], dest[50];
    int weight;
    
    printf("\n--- ROUTE INPUT ---\n");
    printf("Enter routes (CityA, CityB, Distance). Enter 'done' for source city to finish.\n");
    
    while (1) {
        printf("\nSource City (or 'done'): ");
        if (scanf("%49s", src) != 1 || strcmp(src, "done") == 0) {
            clear_input_buffer();
            break;
        }

        printf("Destination City: ");
        if (scanf("%49s", dest) != 1) {
            clear_input_buffer();
            continue;
        }

        printf("Distance/Cost (Weight): ");
        if (scanf("%d", &weight) != 1 || weight <= 0) {
            printf("Invalid weight. Please enter a positive number.\n");
            clear_input_buffer();
            continue;
        }
        
        clear_input_buffer(); 
        
        // Add the edge (cities are added dynamically if they don't exist - F5)
        add_edge(map_graph, src, dest, weight);
        printf("Route added: %s <-> %s (Distance: %d)\n", src, dest, weight);
    }
    printf("--- ROUTE INPUT COMPLETE ---\n");
}

int main() {
    // Start with a small initial capacity (e.g., 4) to force dynamic resizing (F5) early
    struct Graph* map_graph = create_graph(4); 
    if (map_graph == NULL) {
        fprintf(stderr, "Fatal error: Graph creation failed.\n");
        return EXIT_FAILURE;
    }

    printf("Welcome to the Dynamic Map Route Finder!\n");
    printf("Initial map capacity is 4 cities. (Tests Dynamic Resizing - F5)\n");

    // 1. Get user input for routes
    input_routes(map_graph);
    
    if (map_graph->num_vertices < 2) {
        printf("Not enough cities/routes entered for path analysis. Exiting.\n");
        free_graph(map_graph);
        return EXIT_SUCCESS;
    }
    
    char src_name[50], dest_name[50];
    int src_index = -1, dest_index = -1;
    
    // 2. Get user input for analysis start/end points
    while (src_index == -1 || dest_index == -1) {
        printf("\n--- PATH ANALYSIS SETUP ---\n");
        printf("Enter the **Starting City** for analysis: ");
        scanf("%49s", src_name);
        src_index = get_vertex_index(map_graph, src_name);

        printf("Enter the **Destination City** for analysis: ");
        scanf("%49s", dest_name);
        dest_index = get_vertex_index(map_graph, dest_name);
        
        clear_input_buffer();

        if (src_index == -1 || dest_index == -1) {
            printf("Error: One or both cities were not found in the map. Please re-enter.\n");
        }
    }
    
    printf("\n--- RUNNING ANALYSIS for %s to %s ---\n", src_name, dest_name);
    
    // --- 3. Run all pathfinding functionalities ---

    // Functionality 6: Visualization
    printf("\n----------------------------------------------------------------\n");
    printf("--- 6. Visualize Path Traversal Process (BFS Steps) ---\n");
    find_shortest_path_min_stops_visual(map_graph, src_name, dest_name);

    // Functionality 3: Shortest Path by Minimum Stops (BFS)
    printf("\n----------------------------------------------------------------\n");
    printf("--- 3. Shortest Path (Minimum Stops / BFS) ---\n");
    find_shortest_path_min_stops(map_graph, src_name, dest_name);

    // Functionality 3: Shortest Path by Minimum Distance (Dijkstra)
    printf("\n----------------------------------------------------------------\n");
    printf("--- 3. Shortest Path (Minimum Distance / Dijkstra) ---\n");
    find_shortest_path_min_distance(map_graph, src_name, dest_name);
    
    // Functionality 4: All Possible Paths (DFS)
    printf("\n----------------------------------------------------------------\n");
    printf("--- 4. All Possible Paths (DFS) ---\n");
    find_all_paths(map_graph, src_name, dest_name);
    
    printf("\n----------------------------------------------------------------\n");
    
    // Clean up all allocated memory
    free_graph(map_graph);

    return EXIT_SUCCESS;
}