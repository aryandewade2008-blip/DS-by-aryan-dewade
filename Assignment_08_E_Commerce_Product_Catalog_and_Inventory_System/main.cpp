#include <iostream>
#include <iomanip>
using namespace std;

struct Product { int id; string name; double price; int stock; Product* next; };

// ---------- Linked list catalog ----------
class Catalog {
    Product* head = nullptr; int count = 0;
public:
    Product* add(int id, string name, double price, int stock) {
        Product* p = new Product{id, name, price, stock, head};   // insert at head: O(1)
        head = p; count++; return p;
    }
    bool remove(int id) {
        Product *c = head, *prev = nullptr;
        while (c && c->id != id) { prev = c; c = c->next; }
        if (!c) return false;
        if (prev) prev->next = c->next; else head = c->next;
        delete c; count--; return true;
    }
    void display() const {
        cout << left << setw(8) << "ID" << setw(16) << "Product" << setw(10) << "Price" << "Stock\n";
        for (Product* p = head; p; p = p->next)
            cout << left << setw(8) << p->id << setw(16) << p->name << setw(10) << fixed << setprecision(2) << p->price << p->stock << "\n";
        cout << "Total products: " << count << "\n";
    }
};

// ---------- Hash table with open addressing (linear probing) ----------
class HashTable {
    enum State { EMPTY, OCCUPIED, DELETED };
    static const int SIZE = 11;
    Product* slot[SIZE] = {nullptr};
    State st[SIZE] = {EMPTY};
    int hash(int id) const { return id % SIZE; }
public:
    bool insert(Product* p) {
        int h = hash(p->id);
        for (int i = 0; i < SIZE; i++) {
            int idx = (h + i) % SIZE;
            if (st[idx] != OCCUPIED) {
                if (i) cout << "  [collision] ID " << p->id << " home slot " << h << " taken -> placed in slot " << idx << " after " << i << " probe(s)\n";
                slot[idx] = p; st[idx] = OCCUPIED; return true;
            }
        }
        return false;   // table full
    }
    Product* find(int id, int& probes) const {
        int h = hash(id); probes = 0;
        for (int i = 0; i < SIZE; i++) {
            int idx = (h + i) % SIZE; probes++;
            if (st[idx] == EMPTY) return nullptr;
            if (st[idx] == OCCUPIED && slot[idx]->id == id) return slot[idx];
        }
        return nullptr;
    }
    bool remove(int id) {
        int h = hash(id);
        for (int i = 0; i < SIZE; i++) {
            int idx = (h + i) % SIZE;
            if (st[idx] == EMPTY) return false;
            if (st[idx] == OCCUPIED && slot[idx]->id == id) { st[idx] = DELETED; slot[idx] = nullptr; return true; }  // tombstone
        }
        return false;
    }
    void show() const {
        for (int i = 0; i < SIZE; i++) {
            cout << "  slot " << setw(2) << i << ": ";
            if (st[i] == OCCUPIED) cout << slot[i]->id << " (" << slot[i]->name << ")";
            else if (st[i] == DELETED) cout << "<deleted>";
            else cout << "-";
            cout << "\n";
        }
    }
};

Catalog catalog; HashTable idx;

void addProduct(int id, string name, double price, int stock) {
    int pr; if (idx.find(id, pr)) { cout << "Product " << id << " already exists.\n"; return; }
    idx.insert(catalog.add(id, name, price, stock));
    cout << "Added product " << id << " (" << name << ")\n";
}
void updateProduct(int id, double price, int stock) {
    int pr; Product* p = idx.find(id, pr);
    if (!p) { cout << "Update failed: product " << id << " not found.\n"; return; }
    p->price = price; p->stock = stock;
    cout << "Updated product " << id << " -> Rs." << price << ", stock " << stock << "\n";
}
void removeProduct(int id) {
    if (idx.remove(id) && catalog.remove(id)) cout << "Removed discontinued product " << id << "\n";
    else cout << "Remove failed: product " << id << " not found.\n";
}
void lookup(int id) {
    int pr; Product* p = idx.find(id, pr);
    if (p) cout << "Found " << id << ": " << p->name << " Rs." << p->price << " stock " << p->stock << " (" << pr << " probe(s))\n";
    else cout << "Product " << id << " not found (" << pr << " probe(s))\n";
}

int main() {
    cout << "=== Adding products (table size 11, hash = ID % 11) ===\n";
    addProduct(1001, "Laptop",      55000, 12);   // 1001 % 11 = 0
    addProduct(1012, "Headphones",   2499, 80);   // 1012 % 11 = 0 -> collision
    addProduct(1023, "Smartwatch",   7999, 35);   // 1023 % 11 = 0 -> collision
    addProduct(1005, "Keyboard",     1299, 60);
    addProduct(1050, "Mouse",         699, 150);
    addProduct(1001, "Duplicate",       1, 1);

    cout << "\n=== Full catalog (linked list) ===\n";
    catalog.display();
    cout << "\n=== Hash table (open addressing, linear probing) ===\n";
    idx.show();

    cout << "\n=== Fast product lookup ===\n";
    lookup(1023); lookup(1005); lookup(9999);

    cout << "\n=== Update product details ===\n";
    updateProduct(1012, 2199, 95);
    updateProduct(4040, 1, 1);

    cout << "\n=== Remove discontinued product 1012 (uses tombstone) ===\n";
    removeProduct(1012);
    lookup(1023);      // still reachable because of the tombstone
    removeProduct(8888);

    cout << "\n=== Catalog and hash table after removal ===\n";
    catalog.display();
    idx.show();
    return 0;
}
