#include <stdio.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>

#define MAX_CITIES 20 // Can handle up to 20 cities dynamically

char cityNames[MAX_CITIES][50];

// Function to find the vertex with the minimum distance
int minDistance(int dist[], bool sptSet[], int V) {
    int min = INT_MAX, min_index;
    for (int v = 0; v < V; v++)
        if (sptSet[v] == false && dist[v] <= min)
            min = dist[v], min_index = v;
    return min_index;
}

// Function to print the path using city names
void printPath(int parent[], int j) {
    if (parent[j] == -1)
        return;
    printPath(parent, parent[j]);
    printf(" -> %s", cityNames[j]);
}

// Function to print the final shortest path results
void printSolution(int dist[], int V, int parent[], int src) {
    printf("\n=========================================================================\n");
    printf(" OPTIMAL GPS ROUTES FROM: %s\n", cityNames[src]);
    printf("=========================================================================\n");
    printf("%-15s | %-15s | %s\n", "Destination", "Distance", "Route");
    printf("-------------------------------------------------------------------------\n");
    
    for (int i = 0; i < V; i++) {
        if (i != src) {
            if (dist[i] == INT_MAX) {
                printf("%-15s | %-15s | %s\n", cityNames[i], "UNREACHABLE", "No roads connect here.");
            } else {
                printf("%-15s | %d km\t\t  | %s", cityNames[i], dist[i], cityNames[src]);
                printPath(parent, i);
                printf("\n");
            }
        }
    }
    printf("=========================================================================\n");
}

// Function to visually represent the graph as an Adjacency Matrix
void printGraphRepresentation(int graph[MAX_CITIES][MAX_CITIES], int V) {
    printf("\n--- SYSTEM GRAPH REPRESENTATION (Adjacency Matrix) ---\n");
    printf("%-15s", "");
    for(int i = 0; i < V; i++) {
        printf("%-15.14s", cityNames[i]); // .14s truncates long names for formatting
    }
    printf("\n");
    
    for(int i = 0; i < V; i++) {
        printf("%-15.14s", cityNames[i]);
        for(int j = 0; j < V; j++) {
            printf("%-15d", graph[i][j]);
        }
        printf("\n");
    }
    printf("------------------------------------------------------\n");
}

void dijkstra(int graph[MAX_CITIES][MAX_CITIES], int V, int src) {
    int dist[MAX_CITIES]; 
    bool sptSet[MAX_CITIES]; 
    int parent[MAX_CITIES]; 

    for (int i = 0; i < V; i++) {
        parent[src] = -1;
        dist[i] = INT_MAX;
        sptSet[i] = false;
    }
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, sptSet, V);
        sptSet[u] = true;

        for (int v = 0; v < V; v++)
            if (!sptSet[v] && graph[u][v] && dist[u] + graph[u][v] < dist[v]) {
                parent[v] = u;
                dist[v] = dist[u] + graph[u][v];
            }
    }
    printSolution(dist, V, parent, src);
}

int main() {
    int V, source;
    int graph[MAX_CITIES][MAX_CITIES] = {0}; // Initialize all roads to 0

    printf("\n=== DYNAMIC GPS NAVIGATION SYSTEM ===\n");
    
    // 1. DYNAMIC NUMBER OF CITIES
    printf("Enter the number of cities you want to add (Max %d): ", MAX_CITIES);
    scanf("%d", &V);

    if (V <= 1 || V > MAX_CITIES) {
        printf("Invalid number of cities. Must be between 2 and %d.\n", MAX_CITIES);
        return 1;
    }

    // 2. DYNAMIC CITY NAMES
    printf("\nEnter the names of the %d cities (no spaces in names, use underscores like New_York):\n", V);
    for(int i = 0; i < V; i++) {
        printf("City %d: ", i + 1);
        scanf("%49s", cityNames[i]);
    }

    // 3. DISPLAY AVAILABLE CITIES
    printf("\n--- Available Cities ---\n");
    for(int i = 0; i < V; i++) {
        printf("[ID: %d] %s\n", i, cityNames[i]);
    }

    // 4. DYNAMIC DISTANCE INPUT (Undirected Graph)
    printf("\n--- Road Distances ---\n");
    printf("Enter the distance in km. (Type 0 if there is no direct road between them)\n");
    for(int i = 0; i < V; i++) {
        for(int j = i + 1; j < V; j++) { // j = i + 1 prevents asking "Distance from A to A" and duplicates
            int dist;
            printf("Distance between %s and %s: ", cityNames[i], cityNames[j]);
            scanf("%d", &dist);
            graph[i][j] = dist;
            graph[j][i] = dist; // Assumes a two-way road
        }
    }

    // 5. GRAPH REPRESENTATION
    printGraphRepresentation(graph, V);

    // 6. SELECT STARTING POINT
    printf("\nEnter the ID of your Starting City (0 to %d): ", V - 1);
    scanf("%d", &source);

    if(source < 0 || source >= V) {
        printf("Invalid Starting City ID!\n");
        return 1;
    }

    // 7. RUN DIJKSTRA
    printf("\nCalculating routes...\n");
    dijkstra(graph, V, source);

    return 0;
}