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
    vector<string> name;                       // vertex names (locations)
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
        cout << "\n  Total cost = " << dist[t] << " km\n";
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
        for (int i = 0; i < n; i++) cout << "  " << left << setw(18) << name[i] << (dist[i] == INT_MAX ? -1 : dist[i]) << " km\n";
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
        cout << "  Edges selected: " << cnt << ", total cost = " << total << " km\n";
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
        cout << "  Edges selected: " << cnt << ", total cost = " << total << " km\n";
        return total;
    }
};

int main() {
    vector<string> names = {"Central Station", "Airport", "City Hospital", "University", "Tech Park", "Old Market", "Stadium", "Lake Garden"};
    Graph g(names);
    g.addEdge(0, 1, 12);   // Central Station - Airport
    g.addEdge(0, 2, 4);   // Central Station - City Hospital
    g.addEdge(0, 5, 7);   // Central Station - Old Market
    g.addEdge(1, 4, 9);   // Airport - Tech Park
    g.addEdge(2, 3, 5);   // City Hospital - University
    g.addEdge(2, 5, 3);   // City Hospital - Old Market
    g.addEdge(3, 4, 6);   // University - Tech Park
    g.addEdge(3, 6, 8);   // University - Stadium
    g.addEdge(4, 6, 5);   // Tech Park - Stadium
    g.addEdge(5, 7, 6);   // Old Market - Lake Garden
    g.addEdge(6, 7, 4);   // Stadium - Lake Garden
    g.addEdge(1, 7, 15);   // Airport - Lake Garden
    cout << "=== Smart City Road Navigation & Connectivity System ===\n\n";
    g.show();

    cout << "\n=== Graph traversal from Central Station ===\n";
    cout << "BFS: "; g.bfs(0);
    cout << "DFS: "; g.dfs(0);

    cout << "\n=== Shortest path (Dijkstra's algorithm - Greedy) ===\n";
    g.dijkstra(0, 4);
    g.dijkstra(2, 7);
    cout << "\nShortest distance from Central Station to every location:\n";
    g.allDistances(0);

    cout << "\n=== Minimum-cost network ===\n";
    cout << "Kruskal's algorithm (edges sorted by Divide & Conquer merge sort):\n";
    int k = g.kruskal();
    cout << "Prim's algorithm (starting from Central Station):\n";
    int p = g.prim(0);
    cout << "\nBoth algorithms give the same minimum cost: " << (k == p ? "YES" : "NO") << " (" << k << " vs " << p << ")\n";
    return 0;
}
