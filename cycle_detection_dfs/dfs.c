//Detection of Dependency Cycles in a Directed Graph Using DFS
#include <stdio.h>
#include <stdlib.h>

struct Node {     //NODE STRUCTURE
    int v;
    struct Node* next;
};

struct Graph {     //Graph Structure
    int n;
    struct Node** adj;   //The graph structure stores the number of vertices and an array of adjacency lists
};

struct Node* newNode(int v) {
    struct Node* t = (struct Node*)malloc(sizeof(struct Node));
    t->v = v;
    t->next = NULL;
    return t;
}

struct Graph* newGraph(int n) {
    struct Graph* g = (struct Graph*)malloc(sizeof(struct Graph));
    g->n = n;
    g->adj = (struct Node**)malloc(n * sizeof(struct Node*));
    for (int i = 0; i < n; i++) g->adj[i] = NULL;                //Initializes all lists as empty
    return g;
}

void addEdge(struct Graph* g, int s, int d) {
    struct Node* t = newNode(d);
    t->next = g->adj[s];
    g->adj[s] = t;
}

int dfs(struct Graph* g, int v, int vis[], int stk[]) {
    vis[v] = stk[v] = 1;  //node are visited

    for (struct Node* t = g->adj[v]; t; t = t->next) {
        int u = t->v;
        if (!vis[u] && dfs(g, u, vis, stk)) return 1;   //Visit unvisited neighbor
        if (stk[u]) return 1;
    }

    stk[v] = 0;  // remove node from the stack
    return 0;
}

int main() {
    int n, e;
    char c1, c2;

    printf("Enter number of tasks  ");
    scanf("%d", &n);

    struct Graph* g = newGraph(n);

    printf("Enter number of dependencies: ");
    scanf("%d", &e);

    printf("Enter dependencies (example: a b):\n");
    while (e--) {
        scanf(" %c %c", &c1, &c2);
        addEdge(g, c1 - 'a', c2 - 'a');
    }

    int vis[n], stk[n];
    for (int i = 0; i < n; i++)
        vis[i] = stk[i] = 0;

    for (int i = 0; i < n; i++) {
        if (!vis[i] && dfs(g, i, vis, stk)) {
            printf(" Cycle detected! Tasks cannot be completed.\n");
            return 0;
        }
    }

    printf(" No cycle detected. Tasks can be completed.\n");
    return 0;
}
