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
#ifndef GRAPH_H
#define GRAPH_H

#include "Common.h"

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
                }
            }
        }
        return true;
    }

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
        }
    }
};

#endif
