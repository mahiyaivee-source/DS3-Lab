#include <stdio.h>
#include <stdbool.h>
#define MAX_VERTICES 105

enum { NONE, TREE, BACK, FORWARD, CROSS };

int graph[MAX_VERTICES][MAX_VERTICES];

int edgeType[MAX_VERTICES][MAX_VERTICES];

bool visited[MAX_VERTICES];

int parent[MAX_VERTICES], level[MAX_VERTICES];

int disc[MAX_VERTICES], fin[MAX_VERTICES];

int dfsOrder[MAX_VERTICES], dfsCount = 0;

int finishOrder[MAX_VERTICES], finCount = 0;

int vertexCount, timer = 0, treeCount = 0;

bool hasCycle = false;

void initializeGraph(int vertices)
{
    vertexCount = vertices;
    for (int i = 1; i <= vertexCount; ++i)
    {
        visited[i] = false;
        parent[i] = -1;
        level[i] = 0;
        disc[i] = fin[i] = 0;
        for (int j = 1; j <= vertexCount; ++j)
        {
            graph[i][j] = 0;
            edgeType[i][j] = NONE;
        }
    }
}

void addEdge(int source, int destination)
{
    graph[source][destination] = 1;
}

void dfsVisit(int u)
{
    visited[u] = true;
    disc[u] = ++timer;
    dfsOrder[dfsCount++] = u;

    for (int v = 1; v <= vertexCount; ++v)
    {
        if (graph[u][v] == 0) continue;

        if (!visited[v])
        {
            edgeType[u][v] = TREE;
            parent[v] = u;
            level[v] = level[u] + 1;
            dfsVisit(v);
        }
        else if (fin[v] == 0)
        {
            edgeType[u][v] = BACK;
            hasCycle = true;
        }
        else if (disc[u] < disc[v])
        {
            edgeType[u][v] = FORWARD;
        }
        else
        {
            edgeType[u][v] = CROSS;
        }
    }

    fin[u] = ++timer;
    finishOrder[finCount++] = u;
}

int main(void)
{
    int n, m, source, destination;
    scanf("%d %d", &n, &m);
    initializeGraph(n);

    for (int i = 0; i < m; ++i)
    {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(u, v);
    }
    scanf("%d %d", &source, &destination);


    treeCount++;
    dfsVisit(source);
    for (int i = 1; i <= n; ++i)
    {
        if (!visited[i])
        {
            treeCount++;
            dfsVisit(i);
        }
    }

    printf("\nDFS:");
    for (int i = 0; i < dfsCount; ++i)printf(" %d", dfsOrder[i]);
    printf("\n\n");

    printf("Vertex Parent Level Discovery Finishing\n\n");
    for (int i = 1; i <= n; ++i)
        printf("%d %d %d %d %d\n\n", i, parent[i], level[i], disc[i], fin[i]);


   int path[MAX_VERTICES], k = 0, v = destination;
    while (v != -1)
    {
        path[k++] = v;
        if (v == source) break;
        v = parent[v];
    }
    if (k > 0 && path[k - 1] == source)
    {
        printf("Path:");
        for (int i = k - 1; i >= 0; --i) printf(" %d", path[i]);
        printf("\n");
    }
    else
    {
        printf("Path: No path\n\n");
    }

    printf("DFS Trees: %d\n\n", treeCount);

    const char *name[] = {"", "Tree", "Back", "Forward", "Cross"};
    printf("Edge Classification:\n\n");

    for (int u = 1; u <= n; ++u)
        for (int w = 1; w <= n; ++w)
            if (graph[u][w])
                printf("%d -> %d: %s\n\n", u, w, name[edgeType[u][w]]);

    if (hasCycle)
    {
        printf("DAG: No\n");
    }
    else
    {
        printf("DAG: Yes\n");
        printf("Topological Order:");

        for (int i = finCount - 1; i >= 0; --i) printf(" %d", finishOrder[i]);
        printf("\n\n");
    }
    return 0;
}



