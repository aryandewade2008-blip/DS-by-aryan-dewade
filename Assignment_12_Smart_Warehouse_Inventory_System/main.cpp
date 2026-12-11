#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
using namespace std;

struct Product { int id; string name; int qty; };
struct Node { Product p; Node *l = nullptr, *r = nullptr; Node(Product x) : p(x) {} };

Node* insert(Node* n, const Product& p) {
    if (!n) return new Node(p);
    if (p.id < n->p.id) n->l = insert(n->l, p); else if (p.id > n->p.id) n->r = insert(n->r, p);
    return n;
}
Node* search(Node* n, int id) { while (n && n->p.id != id) n = id < n->p.id ? n->l : n->r; return n; }
void pre(Node* n, vector<Product>& o)  { if (n) { o.push_back(n->p); pre(n->l, o); pre(n->r, o); } }
void in(Node* n, vector<Product>& o)   { if (n) { in(n->l, o); o.push_back(n->p); in(n->r, o); } }
void post(Node* n, vector<Product>& o) { if (n) { post(n->l, o); post(n->r, o); o.push_back(n->p); } }
void level(Node* r, vector<Product>& o) {
    queue<Node*> q; if (r) q.push(r);
    while (!q.empty()) { Node* c = q.front(); q.pop(); o.push_back(c->p); if (c->l) q.push(c->l); if (c->r) q.push(c->r); }
}
void report(const string& title, const vector<Product>& v) {
    cout << "\n--- " << title << " ---\n";
    for (auto& p : v) cout << "  " << setw(5) << p.id << "  " << left << setw(14) << p.name << right << " qty " << p.qty << "\n";
}

// ----- Restocking requests with a binary max-heap (urgency = shortage) -----
struct Restock { int productId; string name; int urgency; };
class RestockHeap {
    vector<Restock> h;
public:
    void push(Restock r) {
        h.push_back(r); int i = h.size() - 1;
        while (i > 0 && h[i].urgency > h[(i-1)/2].urgency) { swap(h[i], h[(i-1)/2]); i = (i-1)/2; }
    }
    bool pop(Restock& r) {
        if (h.empty()) return false;
        r = h[0]; h[0] = h.back(); h.pop_back();
        int i = 0, n = h.size();
        while (true) {
            int l = 2*i+1, rr = 2*i+2, b = i;
            if (l < n && h[l].urgency > h[b].urgency) b = l;
            if (rr < n && h[rr].urgency > h[b].urgency) b = rr;
            if (b == i) break;
            swap(h[i], h[b]); i = b;
        }
        return true;
    }
};

int main() {
    Node* root = nullptr;
    vector<Product> items = {{500, "Cement Bag", 300}, {250, "Steel Rod", 40}, {750, "Paint Can", 15},
                             {120, "Bricks", 5000}, {300, "Pipes", 8}, {600, "Tiles", 220}, {900, "Wires", 3}};
    cout << "=== Stocking warehouse (BST on Product ID) ===\n";
    for (auto& p : items) { root = insert(root, p); cout << "Stored " << p.id << " " << p.name << "\n"; }

    vector<Product> o;
    in(root, o);    report("Inorder report (sorted by Product ID)", o);   o.clear();
    pre(root, o);   report("Preorder report", o);                          o.clear();
    post(root, o);  report("Postorder report", o);                         o.clear();
    level(root, o); report("Level-order report", o);

    cout << "\n=== Product lookup ===\n";
    for (int id : {300, 111}) { Node* n = search(root, id); cout << "ID " << id << " : " << (n ? n->p.name + ", qty " + to_string(n->p.qty) : string("not found")) << "\n"; }

    cout << "\n=== Urgent restocking requests (Binary Heap) ===\n";
    RestockHeap heap;
    const int THRESHOLD = 20;
    vector<Product> all; in(root, all);
    for (auto& p : all)
        if (p.qty < THRESHOLD) { heap.push({p.id, p.name, THRESHOLD - p.qty}); cout << "Request raised for " << p.name << " (qty " << p.qty << " < " << THRESHOLD << ")\n"; }
    cout << "\nProcessing most urgent first:\n";
    Restock r;
    while (heap.pop(r)) cout << "  Restock " << r.name << " (ID " << r.productId << "), urgency " << r.urgency << "\n";
    return 0;
}
