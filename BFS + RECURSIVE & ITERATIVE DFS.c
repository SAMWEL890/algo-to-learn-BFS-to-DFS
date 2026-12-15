#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

typedef struct Graph {
    int numVertices;
    Node* adjLists[MAX_VERTICES];
} Graph;

Node* createNode(int v) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

Graph* createGraph(int vertices) {
    if (vertices <= 0 || vertices > MAX_VERTICES) {
        fprintf(stderr, "Invalid vertex count: %d\n", vertices);
        exit(EXIT_FAILURE);
    }
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (!graph) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }
    graph->numVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        graph->adjLists[i] = NULL;
    }
    return graph;
}

void addEdge(Graph* graph, int src, int dest, bool undirected) {
    Node* newNode = createNode(dest);
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;

    if (undirected) {
        newNode = createNode(src);
        newNode->next = graph->adjLists[dest];
        graph->adjLists[dest] = newNode;
    }
}

void freeGraph(Graph* graph) {
    if (!graph) return;
    for (int i = 0; i < graph->numVertices; i++) {
        Node* curr = graph->adjLists[i];
        while (curr) {
            Node* temp = curr;
            curr = curr->next;
            free(temp);
        }
    }
    free(graph);
}

/* --- BFS (Queue: FIFO) --- */
void bfs(Graph* graph, int start) {
    bool visited[MAX_VERTICES] = {false};
    int queue[MAX_VERTICES];
    int front = 0, rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    printf("BFS order: ");
    while (front < rear) {
        int current = queue[front++];
        printf("%d ", current);

        for (Node* temp = graph->adjLists[current]; temp != NULL; temp = temp->next) {
            int adjVertex = temp->vertex;
            if (!visited[adjVertex]) {
                visited[adjVertex] = true;
                queue[rear++] = adjVertex;
            }
        }
    }
    printf("\n");
}

/* --- DFS Recursive (Call Stack) --- */
void dfsRecursiveUtil(Graph* graph, int vertex, bool visited[]) {
    visited[vertex] = true;
    printf("%d ", vertex);

    for (Node* temp = graph->adjLists[vertex]; temp != NULL; temp = temp->next) {
        int adjVertex = temp->vertex;
        if (!visited[adjVertex]) {
            dfsRecursiveUtil(graph, adjVertex, visited);
        }
    }
}

void dfsRecursive(Graph* graph, int start) {
    bool visited[MAX_VERTICES] = {false};
    printf("DFS (recursive) order: ");
    dfsRecursiveUtil(graph, start, visited);
    printf("\n");
}

/* --- DFS Iterative (Explicit Stack: LIFO) --- */
void dfsIterative(Graph* graph, int start) {
    bool visited[MAX_VERTICES] = {false};
    int stack[MAX_VERTICES];
    int top = -1;

    stack[++top] = start;

    printf("DFS (iterative) order: ");
    while (top >= 0) {
        int current = stack[top--];

        if (!visited[current]) {
            visited[current] = true;
            printf("%d ", current);

            /* Collect unvisited neighbors so we push in consistent order */
            int neighbors[MAX_VERTICES];
            int count = 0;
            for (Node* temp = graph->adjLists[current]; temp != NULL; temp = temp->next) {
                if (!visited[temp->vertex]) {
                    neighbors[count++] = temp->vertex;
                }
            }
            for (int i = count - 1; i >= 0; i--) {
                stack[++top] = neighbors[i];
            }
        }
    }
    printf("\n");
}

int main(void) {
    Graph* g = createGraph(6);
    addEdge(g, 0, 1, true);
    addEdge(g, 0, 2, true);
    addEdge(g, 1, 3, true);
    addEdge(g, 1, 4, true);
    addEdge(g, 2, 4, true);
    addEdge(g, 3, 5, true);
    addEdge(g, 4, 5, true);

    bfs(g, 0);
    dfsRecursive(g, 0);
    dfsIterative(g, 0);

    freeGraph(g);
    return 0;
}