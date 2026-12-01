// graph.h - city graph (adjacency matrix) and Dijkstra
#ifndef GRAPH_H
#define GRAPH_H

#include "Common.h"

const int MAX_VERTICES = 64;

const int NT_JUNCTION = 0;
const int NT_HOUSE = 1;
const int NT_AMBULANCE = 2;
const int NT_HOSPITAL_GATE = 3;
// indoor kinds (inside a hospital)
const int NT_GATE = 4;
const int NT_LOBBY = 5;
const int NT_CORRIDOR = 6;
const int NT_LIFT = 7;
const int NT_ROOM = 8;

// result of a shortest path search
struct PathResult
{
    bool reachable;
    int distance;
    int length;                  // how many nodes are in the path
    int nodes[MAX_VERTICES];     // the path, from start to finish
};

void clearPath(PathResult &r)
{
    r.reachable = false;
    r.distance = INF_DIST;
    r.length = 0;
}

class Graph
{
private:
    int road[MAX_VERTICES][MAX_VERTICES];
    char names[MAX_VERTICES][48];
    int types[MAX_VERTICES];
    int count;

public:
    Graph()
    {
        count = 0;
        for (int i = 0; i < MAX_VERTICES; i++)
        {
            names[i][0] = '\0';
            types[i] = NT_JUNCTION;
            for (int j = 0; j < MAX_VERTICES; j++)
                road[i][j] = 0;
        }
    }

    int vertexCount()
    {
        return count;
    }

    bool isValid(int v)
    {
        return v >= 0 && v < count;
    }

    const char *getName(int v)
    {
        if (isValid(v))
            return names[v];
        return "?";
    }

    int getType(int v)
    {
        if (isValid(v))
            return types[v];
        return -1;
    }

    // road length between a and b (0 = no road)
    int getRoad(int a, int b)
    {
        if (!isValid(a) || !isValid(b))
            return 0;
        return road[a][b];
    }

    bool hasEdge(int a, int b)
    {
        return getRoad(a, b) > 0;
    }

    int addVertex(const char name[], int type)
    {
        if (count >= MAX_VERTICES)
        {
            printf("  [Graph] ERROR: graph is full.\n");
            return -1;
        }
        copyStr(names[count], name, 48);
        types[count] = type;
        count++;
        return count - 1;
    }

    bool addEdge(int a, int b, int w)
    {
        if (!isValid(a) || !isValid(b))
        {
            printf("  [Graph] ERROR: invalid vertex in addEdge(%d,%d).\n", a, b);
            return false;
        }
        if (w <= 0)
        {
            printf("  [Graph] ERROR: edge weight must be positive (got %d).\n", w);
            return false;
        }
        if (a == b)
        {
            printf("  [Graph] ERROR: self-loop not allowed.\n");
            return false;
        }
        if (hasEdge(a, b))
        {
            printf("  [Graph] ERROR: duplicate edge %d-%d.\n", a, b);
            return false;
        }
        road[a][b] = w;
        road[b][a] = w;
        return true;
    }

    bool removeEdge(int a, int b)
    {
        if (!hasEdge(a, b))
        {
            printf("  [Graph] NOT FOUND: edge %d-%d.\n", a, b);
            return false;
        }
        road[a][b] = 0;
        road[b][a] = 0;
        return true;
    }

    bool updateEdgeWeight(int a, int b, int w)
    {
        if (w <= 0)
        {
            printf("  [Graph] ERROR: edge weight must be positive.\n");
            return false;
        }
        if (!hasEdge(a, b))
        {
            printf("  [Graph] NOT FOUND: edge %d-%d.\n", a, b);
            return false;
        }
        road[a][b] = w;
        road[b][a] = w;
        return true;
    }

    int findByName(const char name[])
    {
        for (int i = 0; i < count; i++)
            if (strcmp(names[i], name) == 0)
                return i;
        return -1;
    }

    bool dijkstraAll(int src, int dist[], int parent[])
    {
        int visited[MAX_VERTICES];

        if (count == 0)
        {
            printf("  [Graph] ERROR: graph is empty.\n");
            return false;
        }
        if (!isValid(src))
        {
            printf("  [Graph] ERROR: invalid source vertex %d.\n", src);
            return false;
        }

        for (int i = 0; i < count; i++)
        {
            dist[i] = INF_DIST;
            parent[i] = -1;
            visited[i] = 0;
        }
        dist[src] = 0;

        for (int step = 0; step < count; step++)
        {
            // pick the unvisited vertex with the smallest distance
            int current = -1;
            int best = INF_DIST;
            for (int i = 0; i < count; i++)
            {
                if (visited[i] == 0 && dist[i] < best)
                {
                    best = dist[i];
                    current = i;
                }
            }
            if (current == -1)
                break;                       // the rest cannot be reached

            visited[current] = 1;

            // try to improve the neighbours of 'current'
            for (int next = 0; next < count; next++)
            {
                if (road[current][next] > 0 && visited[next] == 0)
                {
                    int newDist = dist[current] + road[current][next];
                    if (newDist < dist[next])
                    {
                        dist[next] = newDist;
                        parent[next] = current;
                    }
                }
            }
        }
        return true;
    }

    bool dijkstraShortestPath(int src, int target, PathResult &out)
    {
        int dist[MAX_VERTICES];
        int parent[MAX_VERTICES];
        int temp[MAX_VERTICES];

        clearPath(out);

        if (count == 0)
        {
            printf("  [Graph] ERROR: graph is empty.\n");
            return false;
        }
        if (!isValid(src) || !isValid(target))
        {
            printf("  [Graph] ERROR: invalid vertex (source %d, target %d).\n", src, target);
            return false;
        }

        dijkstraAll(src, dist, parent);

        if (dist[target] >= INF_DIST)
            return true;                     // reachable stays false

        // walk backwards from the target to the source
        int len = 0;
        for (int v = target; v != -1; v = parent[v])
        {
            temp[len] = v;
            len++;
        }
        // reverse it so the path goes start -> finish
        for (int i = 0; i < len; i++)
            out.nodes[i] = temp[len - 1 - i];

        out.length = len;
        out.reachable = true;
        out.distance = dist[target];
        return true;
    }

    // writes the path as text:  A -> B -> C
    void formatPath(PathResult &r, char buf[], int bufSize)
    {
        if (buf == NULL || bufSize <= 0)
            return;

        if (!r.reachable)
        {
            copyStr(buf, "(no path)", bufSize);
            return;
        }

        buf[0] = '\0';
        for (int i = 0; i < r.length; i++)
        {
            const char *nm = getName(r.nodes[i]);
            int needed = (int)strlen(buf) + (int)strlen(nm) + 5;
            if (needed >= bufSize)
                break;                       // no more room
            if (i > 0)
                strcat(buf, " -> ");
            strcat(buf, nm);
        }
    }

    // prints every vertex and its roads (console)
    void display()
    {
        if (count == 0)
        {
            printf("  (graph is empty)\n");
            return;
        }
        for (int i = 0; i < count; i++)
        {
            printf("  [%2d] %-34s : ", i, names[i]);
            bool any = false;
            for (int j = 0; j < count; j++)
            {
                if (road[i][j] > 0)
                {
                    printf("%d(%dm) ", j, road[i][j]);
                    any = true;
                }
            }
            if (!any)
                printf("(no roads)");
            printf("\n");
        }
    }
};

#endif
