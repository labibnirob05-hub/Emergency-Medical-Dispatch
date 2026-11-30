#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <climits>
using namespace std;

// Weighted graph represented by custom adjacency linked lists.
class Graph {
private:
    struct Edge {
        int to;
        int weight;
        Edge* next;
        Edge(int destination, int cost) {
            to = destination;
            weight = cost;
            next = 0;
        }
    };

    struct Vertex {
        int id;
        Edge* head;
        bool used;
        Vertex() {
            id = -1;
            head = 0;
            used = false;
        }
    };

    Vertex* vertices;
    int maxVertices;
    int vertexCount;

    int findIndex(int id) const {
        for (int i = 0; i < vertexCount; i++)
            if (vertices[i].id == id) return i;
        return -1;
    }

public:
    Graph(int maximum = 30) {
        maxVertices = maximum;
        vertexCount = 0;
        vertices = new Vertex[maxVertices];
    }

    ~Graph() {
        for (int i = 0; i < vertexCount; i++) {
            Edge* current = vertices[i].head;
            while (current != 0) {
                Edge* old = current;
                current = current->next;
                delete old;
            }
        }
        delete[] vertices;
    }

    bool addVertex(int id) {
        if (findIndex(id) != -1) return true;
        if (vertexCount == maxVertices) {
            cout << "Graph is full; cannot add vertex " << id << ".\n";
            return false;
        }
        vertices[vertexCount].id = id;
        vertices[vertexCount].head = 0;
        vertexCount++;
        return true;
    }

    bool addEdge(int from, int to, int weight, bool twoWay = true) {
        if (weight < 0) {
            cout << "Dijkstra requires non-negative edge weights.\n";
            return false;
        }
        int a = findIndex(from);
        int b = findIndex(to);
        if (a == -1 || b == -1) {
            cout << "Cannot add edge: source or destination node is missing.\n";
            return false;
        }
        Edge* e = new Edge(to, weight);
        e->next = vertices[a].head;
        vertices[a].head = e;

        if (twoWay) {
            Edge* reverse = new Edge(from, weight);
            reverse->next = vertices[b].head;
            vertices[b].head = reverse;
        }
        return true;
    }

    // Prints shortest distance and route. Returns false when unreachable.
    bool dijkstraShortestPath(int source, int target) const {
        int sourceIndex = findIndex(source);
        int targetIndex = findIndex(target);
        if (sourceIndex == -1 || targetIndex == -1) {
            cout << "Route error: source or target node does not exist.\n";
            return false;
        }

        int* distance = new int[vertexCount];
        int* previous = new int[vertexCount];
        bool* visited = new bool[vertexCount];

        for (int i = 0; i < vertexCount; i++) {
            distance[i] = INT_MAX;
            previous[i] = -1;
            visited[i] = false;
        }
        distance[sourceIndex] = 0;

        for (int step = 0; step < vertexCount; step++) {
            int best = -1;
            for (int i = 0; i < vertexCount; i++) {
                if (!visited[i] && distance[i] != INT_MAX &&
                    (best == -1 || distance[i] < distance[best]))
                    best = i;
            }
            if (best == -1) break;
            visited[best] = true;

            Edge* edge = vertices[best].head;
            while (edge != 0) {
                int nextIndex = findIndex(edge->to);
                if (nextIndex != -1 && !visited[nextIndex] &&
                    distance[best] <= INT_MAX - edge->weight &&
                    distance[best] + edge->weight < distance[nextIndex]) {
                    distance[nextIndex] = distance[best] + edge->weight;
                    previous[nextIndex] = best;
                }
                edge = edge->next;
            }
        }

        if (distance[targetIndex] == INT_MAX) {
            cout << "No route found from node " << source
                 << " to node " << target << ".\n";
            delete[] distance;
            delete[] previous;
            delete[] visited;
            return false;
        }

        int* path = new int[vertexCount];
        int pathLength = 0;
        int current = targetIndex;
        while (current != -1 && pathLength < vertexCount) {
            path[pathLength++] = vertices[current].id;
            if (current == sourceIndex) break;
            current = previous[current];
        }

        cout << "Shortest route: ";
        for (int i = pathLength - 1; i >= 0; i--) {
            cout << path[i];
            if (i > 0) cout << " -> ";
        }
        cout << "\nTotal distance/cost: " << distance[targetIndex] << "\n";

        delete[] path;
        delete[] distance;
        delete[] previous;
        delete[] visited;
        return true;
    }
};

#endif
