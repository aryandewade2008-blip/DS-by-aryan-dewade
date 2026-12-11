#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Edge { int u, v, w; };

class Graph {
    int n;
    vector<string> name;                       // vertex names (airports)
    vector<vector<pair<int,int>>> adj;         // adjacency list: (neighbour, weight)
    vector<Edge> edges;                        // edge list (for Kruskal)

    // ---- Divide and Conquer: merge sort on the edge list ----
    void mergeSort(vector<Edge>& a, int l, int r) {
        if (l >= r) return;
        int m = (l + r) / 2;
        mergeSort(a, l, m);                    // divide
        mergeSort(a, m + 1, r);
        vector<Edge> tmp; int i = l, j = m + 1;   // conquer / combine
        while (i <= m && j <= r) tmp.push_back(a[i].w <= a[j].w ? a[i++] : a[j++]);
        while (i <= m) tmp.push_back(a[i++]);
        while (j <= r) tmp.push_back(a[j++]);
        for (int k = 0; k < (int)tmp.size(); k++) a[l + k] = tmp[k];
    }
    int findSet(vector<int>& p, int x) { return p[x] == x ? x : p[x] = findSet(p, p[x]); }   // path compression
    void dfsUtil(int u, vector<bool>& vis) {
        vis[u] = true; cout << name[u] << " ";
        for (auto& e : adj[u]) if (!vis[e.first]) dfsUtil(e.first, vis);
    }
    void printPath(const vector<int>& par, int v) { if (par[v] != -1) { printPath(par, par[v]); cout << " -> "; } cout << name[v]; }
public:
    Graph(const vector<string>& names) : n(names.size()), name(names), adj(names.size()) {}
    void addEdge(int u, int v, int w) { adj[u].push_back({v, w}); adj[v].push_back({u, w}); edges.push_back({u, v, w}); }

    void show() {
        cout << "Adjacency list:\n";
        for (int i = 0; i < n; i++) {
            cout << "  " << left << setw(18) << name[i] << ":";
            for (auto& e : adj[i]) cout << " " << name[e.first] << "(" << e.second << ")";
            cout << "\n";
        }
    }
    void bfs(int s) {
        vector<bool> vis(n, false); queue<int> q; q.push(s); vis[s] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop(); cout << name[u] << " ";
            for (auto& e : adj[u]) if (!vis[e.first]) { vis[e.first] = true; q.push(e.first); }
        }
        cout << "\n";
    }
    void dfs(int s) { vector<bool> vis(n, false); dfsUtil(s, vis); cout << "\n"; }

    // ---- Dijkstra (Greedy): always settle the nearest unsettled vertex ----
    void dijkstra(int s, int t) {
        vector<int> dist(n, INT_MAX), par(n, -1);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        dist[s] = 0; pq.push({0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;
            for (auto& e : adj[u])
                if (dist[u] + e.second < dist[e.first]) { dist[e.first] = dist[u] + e.second; par[e.first] = u; pq.push({dist[e.first], e.first}); }
        }
        if (dist[t] == INT_MAX) { cout << "No route from " << name[s] << " to " << name[t] << "\n"; return; }
        cout << "Shortest route " << name[s] << " to " << name[t] << ": "; printPath(par, t);
        cout << "\n  Total cost = " << dist[t] << " hours\n";
    }
    void allDistances(int s) {
        vector<int> dist(n, INT_MAX);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        dist[s] = 0; pq.push({0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;
            for (auto& e : adj[u]) if (dist[u] + e.second < dist[e.first]) { dist[e.first] = dist[u] + e.second; pq.push({dist[e.first], e.first}); }
        }
        for (int i = 0; i < n; i++) cout << "  " << left << setw(18) << name[i] << (dist[i] == INT_MAX ? -1 : dist[i]) << " hours\n";
    }

    // ---- Kruskal (Greedy + Divide & Conquer sort) ----
    int kruskal() {
        vector<Edge> e = edges; mergeSort(e, 0, (int)e.size() - 1);
        vector<int> p(n); for (int i = 0; i < n; i++) p[i] = i;
        int total = 0, cnt = 0;
        for (auto& x : e) {
            int a = findSet(p, x.u), b = findSet(p, x.v);
            if (a != b) { p[a] = b; total += x.w; cnt++; cout << "  " << name[x.u] << " - " << name[x.v] << " (" << x.w << ")\n"; }
        }
        cout << "  Edges selected: " << cnt << ", total cost = " << total << " hours\n";
        return total;
    }
    // ---- Prim (Greedy): grow the tree by the cheapest crossing edge ----
    int prim(int s) {
        vector<bool> in(n, false);
        priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<tuple<int,int,int>>> pq;   // (w, to, from)
        pq.push({0, s, -1}); int total = 0, cnt = 0;
        while (!pq.empty()) {
            auto [w, u, from] = pq.top(); pq.pop();
            if (in[u]) continue;
            in[u] = true; total += w;
            if (from != -1) { cnt++; cout << "  " << name[from] << " - " << name[u] << " (" << w << ")\n"; }
            for (auto& e : adj[u]) if (!in[e.first]) pq.push({e.second, e.first, u});
        }
        cout << "  Edges selected: " << cnt << ", total cost = " << total << " hours\n";
        return total;
    }
};

int main() {
    vector<string> names = {"Pune", "Mumbai", "Delhi", "Bengaluru", "Chennai", "Kolkata", "Hyderabad"};
    Graph g(names);
    g.addEdge(0, 1, 1);   // Pune - Mumbai
    g.addEdge(0, 3, 2);   // Pune - Bengaluru
    g.addEdge(1, 2, 3);   // Mumbai - Delhi
    g.addEdge(1, 6, 2);   // Mumbai - Hyderabad
    g.addEdge(2, 5, 3);   // Delhi - Kolkata
    g.addEdge(2, 6, 4);   // Delhi - Hyderabad
    g.addEdge(3, 4, 1);   // Bengaluru - Chennai
    g.addEdge(3, 6, 2);   // Bengaluru - Hyderabad
    g.addEdge(4, 5, 4);   // Chennai - Kolkata
    g.addEdge(4, 6, 3);   // Chennai - Hyderabad
    g.addEdge(5, 1, 6);   // Kolkata - Mumbai
    cout << "=== Airline Route and Flight Management System ===\n\n";
    g.show();

    cout << "\n=== Graph traversal from Pune ===\n";
    cout << "BFS: "; g.bfs(0);
    cout << "DFS: "; g.dfs(0);

    cout << "\n=== Shortest path (Dijkstra's algorithm - Greedy) ===\n";
    g.dijkstra(0, 5);
    g.dijkstra(3, 2);
    cout << "\nShortest distance from Pune to every airport:\n";
    g.allDistances(0);

    cout << "\n=== Minimum-cost network ===\n";
    cout << "Kruskal's algorithm (edges sorted by Divide & Conquer merge sort):\n";
    int k = g.kruskal();
    cout << "Prim's algorithm (starting from Pune):\n";
    int p = g.prim(0);
    cout << "\nBoth algorithms give the same minimum cost: " << (k == p ? "YES" : "NO") << " (" << k << " vs " << p << ")\n";
    return 0;
}
