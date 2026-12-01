<<<<<<< HEAD
// graph.h - city graph (adjacency matrix) and Dijkstra
=======
// ============================================================================
//  Graph.h  -  Custom weighted Graph (adjacency list) + Dijkstra's algorithm
//
//  * Adjacency list = dynamic array of vertices, each owning a singly linked
//    list of EdgeNode objects.  No STL container is used.
//  * Dijkstra uses our own binary Min-Heap (class MinHeap below) with lazy
//    deletion as its priority queue.
//  * The same class models BOTH the outdoor city road map and every
//    hospital's indoor floor plan (gate -> lobby -> lift -> corridor -> room).
//
//  Complexity summary (V = vertices, E = edges)
//  -------------------------------------------------------------------------
//  addVertex()            Time O(1) amortised (array doubling)   Space O(1)
//  addEdge()              Time O(deg(u)+deg(v)) duplicate check  Space O(1)
//  removeEdge()           Time O(deg(u)+deg(v))                  Space O(1)
//  updateEdgeWeight()     Time O(deg(u)+deg(v))                  Space O(1)
//  hasEdge()              Time O(deg(u))                         Space O(1)
//  findByName()           Time O(V)                              Space O(1)
//  dijkstraAll()          Time O((V+E) log V)                    Space O(V+E) heap
//  dijkstraShortestPath() Time O((V+E) log V)                    Space O(V)
//  display()              Time O(V+E)                            Space O(1)
//  Whole structure        Space O(V+E)
// ============================================================================
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
#ifndef GRAPH_H
#define GRAPH_H

#include "Common.h"

<<<<<<< HEAD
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
=======
// ----------------------------------------------------------------- Node kinds
enum NodeType {
    NT_JUNCTION = 0, NT_HOUSE, NT_AMBULANCE, NT_HOSPITAL_GATE,   // outdoor
    NT_GATE, NT_LOBBY, NT_CORRIDOR, NT_LIFT, NT_ROOM             // indoor
};

// --------------------------------------------------------------- Edge (list node)
struct EdgeNode {
    int       to;
    int       weight;     // meters
    EdgeNode* next;
    EdgeNode(int t, int w, EdgeNode* n) : to(t), weight(w), next(n) {}
};

struct Vertex {
    std::string name;
    int         type;
    EdgeNode*   head;     // head of the adjacency linked list
    Vertex() : type(NT_JUNCTION), head(nullptr) {}
};

// ------------------------------------------------------------- Path result
// Holds the nodes of a shortest path (source ... target) and its total length.
struct PathResult {
    bool reachable;
    int  distance;
    int  length;          // number of nodes in the path
    int* nodes;

    PathResult() : reachable(false), distance(INF_DIST), length(0), nodes(nullptr) {}
    PathResult(const PathResult& o) : reachable(o.reachable), distance(o.distance), length(o.length), nodes(nullptr) {
        if (o.nodes) { nodes = new int[length]; for (int i = 0; i < length; i++) nodes[i] = o.nodes[i]; }
    }
    PathResult& operator=(const PathResult& o) {
        if (this == &o) return *this;
        delete[] nodes; nodes = nullptr;
        reachable = o.reachable; distance = o.distance; length = o.length;
        if (o.nodes) { nodes = new int[length]; for (int i = 0; i < length; i++) nodes[i] = o.nodes[i]; }
        return *this;
    }
    ~PathResult() { delete[] nodes; }
};

// ------------------------------------------------- Custom binary Min-Heap
// Priority queue for Dijkstra.  push/pop are O(log n).
class MinHeap {
    struct Item { int dist; int node; };
    Item* a; int n; int cap;
    MinHeap(const MinHeap&); MinHeap& operator=(const MinHeap&);
public:
    MinHeap() : a(new Item[16]), n(0), cap(16) {}
    ~MinHeap() { delete[] a; }
    bool empty() const { return n == 0; }

    void push(int d, int v) {
        if (n == cap) {                         // grow: double the array
            Item* b = new Item[cap * 2];
            for (int i = 0; i < n; i++) b[i] = a[i];
            delete[] a; a = b; cap *= 2;
        }
        int i = n++;
        a[i].dist = d; a[i].node = v;
        while (i > 0) {                         // sift up
            int p = (i - 1) / 2;
            if (a[p].dist <= a[i].dist) break;
            Item t = a[p]; a[p] = a[i]; a[i] = t; i = p;
        }
    }
    bool pop(int& d, int& v) {
        if (n == 0) return false;
        d = a[0].dist; v = a[0].node;
        a[0] = a[--n];
        int i = 0;
        for (;;) {                              // sift down
            int l = 2 * i + 1, r = l + 1, m = i;
            if (l < n && a[l].dist < a[m].dist) m = l;
            if (r < n && a[r].dist < a[m].dist) m = r;
            if (m == i) break;
            Item t = a[m]; a[m] = a[i]; a[i] = t; i = m;
        }
        return true;
    }
};

// ------------------------------------------------------------------- Graph
class Graph {
private:
    Vertex* verts;
    int     vcount;
    int     vcap;
    Graph(const Graph&); Graph& operator=(const Graph&);

public:
    Graph() : verts(new Vertex[16]), vcount(0), vcap(16) {}
    ~Graph() {
        for (int i = 0; i < vcount; i++) {
            EdgeNode* e = verts[i].head;
            while (e) { EdgeNode* nx = e->next; delete e; e = nx; }
        }
        delete[] verts;
    }

    int  vertexCount() const { return vcount; }
    bool isValid(int v) const { return v >= 0 && v < vcount; }
    const std::string& getName(int v) const { static std::string bad = "?"; return isValid(v) ? verts[v].name : bad; }
    int  getType(int v) const { return isValid(v) ? verts[v].type : -1; }

    // ---- addVertex: returns the new vertex id (0,1,2,...)
    int addVertex(const std::string& name, int type) {
        if (vcount == vcap) {
            Vertex* b = new Vertex[vcap * 2];
            for (int i = 0; i < vcount; i++) b[i] = verts[i];
            delete[] verts; verts = b; vcap *= 2;
        }
        verts[vcount].name = name;
        verts[vcount].type = type;
        verts[vcount].head = nullptr;
        return vcount++;
    }

    bool hasEdge(int u, int v) const {
        if (!isValid(u) || !isValid(v)) return false;
        for (EdgeNode* e = verts[u].head; e; e = e->next) if (e->to == v) return true;
        return false;
    }

    // ---- addEdge: undirected by default (a road can be driven both ways).
    // Edge cases: invalid vertex, non-positive weight, self-loop, duplicate edge.
    bool addEdge(int u, int v, int w, bool directed = false) {
        if (!isValid(u) || !isValid(v)) {
            std::cout << "  [Graph] ERROR: invalid vertex in addEdge(" << u << "," << v << ").\n";
            return false;
        }
        if (w <= 0) { std::cout << "  [Graph] ERROR: edge weight must be positive (got " << w << ").\n"; return false; }
        if (u == v) { std::cout << "  [Graph] ERROR: self-loop not allowed.\n"; return false; }
        if (hasEdge(u, v)) { std::cout << "  [Graph] ERROR: duplicate edge " << u << "-" << v << ".\n"; return false; }
        verts[u].head = new EdgeNode(v, w, verts[u].head);
        if (!directed) verts[v].head = new EdgeNode(u, w, verts[v].head);
        return true;
    }

    bool removeEdge(int u, int v, bool directed = false) {
        if (!hasEdge(u, v)) { std::cout << "  [Graph] NOT FOUND: edge " << u << "-" << v << ".\n"; return false; }
        removeOne(u, v);
        if (!directed) removeOne(v, u);
        return true;
    }

    bool updateEdgeWeight(int u, int v, int w, bool directed = false) {
        if (w <= 0) { std::cout << "  [Graph] ERROR: edge weight must be positive.\n"; return false; }
        if (!hasEdge(u, v)) { std::cout << "  [Graph] NOT FOUND: edge " << u << "-" << v << ".\n"; return false; }
        for (EdgeNode* e = verts[u].head; e; e = e->next) if (e->to == v) e->weight = w;
        if (!directed) for (EdgeNode* e = verts[v].head; e; e = e->next) if (e->to == u) e->weight = w;
        return true;
    }

    int findByName(const std::string& name) const {
        for (int i = 0; i < vcount; i++) if (verts[i].name == name) return i;
        return -1;
    }

    // ---- Dijkstra from one source to ALL vertices.
    // dist[] and parent[] must have vertexCount() elements (allocated by caller).
    // Time O((V+E) log V), Space O(V+E) for the lazy-deletion heap.
    bool dijkstraAll(int src, int* dist, int* parent) const {
        if (vcount == 0) { std::cout << "  [Graph] ERROR: graph is empty.\n"; return false; }
        if (!isValid(src)) { std::cout << "  [Graph] ERROR: invalid source vertex " << src << ".\n"; return false; }
        for (int i = 0; i < vcount; i++) { dist[i] = INF_DIST; parent[i] = -1; }
        dist[src] = 0;
        MinHeap pq;
        pq.push(0, src);
        int d, u;
        while (pq.pop(d, u)) {
            if (d > dist[u]) continue;                    // stale entry (lazy deletion)
            for (EdgeNode* e = verts[u].head; e; e = e->next) {
                int nd = d + e->weight;
                if (nd < dist[e->to]) {                   // relax edge
                    dist[e->to] = nd;
                    parent[e->to] = u;
                    pq.push(nd, e->to);
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
                }
            }
        }
        return true;
    }

<<<<<<< HEAD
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
=======
    // ---- Dijkstra source -> target with full path reconstruction.
    // Edge cases: empty graph, invalid vertex, unreachable target.
    // Returns true if the inputs were valid (check out.reachable for the result).
    bool dijkstraShortestPath(int src, int tgt, PathResult& out) const {
        out = PathResult();
        if (vcount == 0) { std::cout << "  [Graph] ERROR: graph is empty.\n"; return false; }
        if (!isValid(src) || !isValid(tgt)) {
            std::cout << "  [Graph] ERROR: invalid vertex (source " << src << ", target " << tgt << ").\n";
            return false;
        }
        int* dist = new int[vcount];
        int* parent = new int[vcount];
        dijkstraAll(src, dist, parent);
        if (dist[tgt] >= INF_DIST) {                      // no path exists
            out.reachable = false;
            delete[] dist; delete[] parent;
            return true;
        }
        int len = 0;
        for (int v = tgt; v != -1; v = parent[v]) len++;
        out.nodes = new int[len];
        out.length = len;
        int idx = len - 1;
        for (int v = tgt; v != -1; v = parent[v]) out.nodes[idx--] = v;   // walk parents backwards
        out.reachable = true;
        out.distance = dist[tgt];
        delete[] dist; delete[] parent;
        return true;
    }

    // Human-readable path:  A -> B -> C
    std::string pathToString(const PathResult& r) const {
        if (!r.reachable) return "(no path)";
        std::string s;
        for (int i = 0; i < r.length; i++) {
            if (i) s += " -> ";
            s += verts[r.nodes[i]].name;
        }
        return s;
    }

    void display() const {
        if (vcount == 0) { std::cout << "  (graph is empty)\n"; return; }
        for (int i = 0; i < vcount; i++) {
            std::cout << "  [" << std::setw(2) << i << "] " << std::left << std::setw(34) << verts[i].name << std::right << " : ";
            if (!verts[i].head) std::cout << "(no roads)";
            for (EdgeNode* e = verts[i].head; e; e = e->next) std::cout << e->to << "(" << e->weight << "m) ";
            std::cout << "\n";
        }
    }

private:
    void removeOne(int u, int v) {
        EdgeNode* prev = nullptr;
        for (EdgeNode* e = verts[u].head; e; prev = e, e = e->next) {
            if (e->to == v) {
                if (prev) prev->next = e->next; else verts[u].head = e->next;
                delete e;
                return;
            }
>>>>>>> ebf516b17756135dce14bc5eb44fe2a5a1a7e1f5
        }
    }
};

#endif
