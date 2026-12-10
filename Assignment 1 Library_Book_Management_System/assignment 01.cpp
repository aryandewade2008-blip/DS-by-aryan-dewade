#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Book { int id; string title, dept; int copies; };

struct Node {
    Book b; Node *left, *right;
    Node(const Book& x) : b(x), left(nullptr), right(nullptr) {}
};

class LibraryBST {
    Node* root = nullptr;

    Node* insert(Node* n, const Book& b) {
        if (!n) return new Node(b);
        if (b.id < n->b.id) n->left = insert(n->left, b);
        else if (b.id > n->b.id) n->right = insert(n->right, b);
        else cout << "  [!] Book ID " << b.id << " already exists. Ignored.\n";
        return n;
    }
    Node* minNode(Node* n) { while (n->left) n = n->left; return n; }
    Node* remove(Node* n, int id, bool& ok) {
        if (!n) return nullptr;
        if (id < n->b.id) n->left = remove(n->left, id, ok);
        else if (id > n->b.id) n->right = remove(n->right, id, ok);
        else {
            ok = true;
            if (!n->left)  { Node* t = n->right; delete n; return t; }
            if (!n->right) { Node* t = n->left;  delete n; return t; }
            Node* s = minNode(n->right);          // inorder successor
            n->b = s->b;
            bool d = false;
            n->right = remove(n->right, s->b.id, d);
        }
        return n;
    }
    void inorder(Node* n, vector<Book>& o)   { if (!n) return; inorder(n->left, o); o.push_back(n->b); inorder(n->right, o); }
    void preorder(Node* n, vector<Book>& o)  { if (!n) return; o.push_back(n->b); preorder(n->left, o); preorder(n->right, o); }
    void postorder(Node* n, vector<Book>& o) { if (!n) return; postorder(n->left, o); postorder(n->right, o); o.push_back(n->b); }
public:
    void add(const Book& b) { root = insert(root, b); }
    bool removeBook(int id) { bool ok = false; root = remove(root, id, ok); return ok; }
    Node* searchById(int id) {
        Node* c = root;
        while (c) {
            if (id == c->b.id) return c;
            c = (id < c->b.id) ? c->left : c->right;
        }
        return nullptr;
    }
    vector<Book> traverse(char type) {
        vector<Book> o;
        if (type == 'I') inorder(root, o);
        else if (type == 'P') preorder(root, o);
        else postorder(root, o);
        return o;
    }
};

void printBooks(const string& title, const vector<Book>& v) {
    cout << "\n--- " << title << " ---\n";
    cout << left << setw(6) << "ID" << setw(32) << "Title" << setw(12) << "Dept" << "Copies\n";
    for (auto& b : v)
        cout << left << setw(6) << b.id << setw(32) << b.title << setw(12) << b.dept << b.copies << "\n";
}

int main() {
    LibraryBST lib;
    lib.add({105, "Data Structures in C++", "CSE", 4});
    lib.add({102, "Operating Systems", "CSE", 0});
    lib.add({110, "Digital Electronics", "ECE", 3});
    lib.add({101, "Artificial Intelligence", "AI", 5});
    lib.add({104, "Machine Learning", "AI", 2});
    lib.add({108, "Signals and Systems", "ECE", 0});
    lib.add({112, "Engineering Mathematics", "MATH", 6});
    lib.add({105, "Duplicate Entry Test", "CSE", 1});

    printBooks("All books (Inorder = sorted by Book ID)", lib.traverse('I'));
    printBooks("Preorder traversal", lib.traverse('P'));
    printBooks("Postorder traversal", lib.traverse('T'));

    cout << "\n=== Search by Book ID (BST search) ===\n";
    for (int id : {104, 999}) {
        Node* r = lib.searchById(id);
        if (r) cout << "Found ID " << id << ": " << r->b.title << " [" << r->b.dept << "]\n";
        else   cout << "Book ID " << id << " not found.\n";
    }

    cout << "\n=== Search by Title (linear scan of inorder list) ===\n";
    string key = "Machine Learning";
    bool found = false;
    for (auto& b : lib.traverse('I'))
        if (b.title == key) { cout << "Found \"" << key << "\" with ID " << b.id << "\n"; found = true; }
    if (!found) cout << "Title not found.\n";

    cout << "\n=== Delete book 102 and 110 ===\n";
    cout << "Delete 102: " << (lib.removeBook(102) ? "done" : "not found") << "\n";
    cout << "Delete 110: " << (lib.removeBook(110) ? "done" : "not found") << "\n";
    cout << "Delete 777: " << (lib.removeBook(777) ? "done" : "not found") << "\n";

    vector<Book> all = lib.traverse('I');
    sort(all.begin(), all.end(), [](const Book& a, const Book& b) { return a.title < b.title; });
    printBooks("Books sorted by Title", all);

    vector<Book> avail;
    for (auto& b : all) if (b.copies > 0) avail.push_back(b);
    printBooks("Report: available books (copies > 0)", avail);

    cout << "\n=== Department-wise organisation ===\n";
    map<string, vector<Book>> byDept;
    for (auto& b : lib.traverse('I')) byDept[b.dept].push_back(b);
    for (auto& d : byDept) {
        cout << d.first << " (" << d.second.size() << " books): ";
        for (size_t i = 0; i < d.second.size(); i++)
            cout << d.second[i].title << (i + 1 < d.second.size() ? ", " : "\n");
    }
    return 0;
}
