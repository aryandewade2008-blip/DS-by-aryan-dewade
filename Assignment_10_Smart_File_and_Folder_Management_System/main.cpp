#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// ================= Directory tree (general tree) =================
struct DirNode {
    string name; bool isDir;
    vector<DirNode*> kids; DirNode* parent;
    DirNode(string n, bool d, DirNode* p) : name(n), isDir(d), kids(), parent(p) {}
};

DirNode* findNode(DirNode* r, const string& nm) {                 // DFS search
    if (r->name == nm) return r;
    for (auto k : r->kids) if (DirNode* f = findNode(k, nm)) return f;
    return nullptr;
}
string pathOf(DirNode* n) { return n->parent ? pathOf(n->parent) + "/" + n->name : n->name; }

bool createNode(DirNode* root, const string& parent, const string& name, bool isDir) {
    DirNode* p = findNode(root, parent);
    if (!p || !p->isDir || findNode(root, name)) return false;
    p->kids.push_back(new DirNode(name, isDir, p));
    return true;
}
void freeTree(DirNode* n) { for (auto k : n->kids) freeTree(k); delete n; }
bool deleteNode(DirNode* root, const string& name) {
    DirNode* n = findNode(root, name);
    if (!n || !n->parent) return false;
    auto& s = n->parent->kids;
    for (size_t i = 0; i < s.size(); i++) if (s[i] == n) { s.erase(s.begin() + i); break; }
    freeTree(n); return true;
}
void showTree(DirNode* n, int d) {                                // preorder display
    cout << string(d * 3, ' ') << (d ? "|- " : "") << n->name << (n->isDir ? "/" : "") << "\n";
    for (auto k : n->kids) showTree(k, d + 1);
}
void postorderTree(DirNode* n) { for (auto k : n->kids) postorderTree(k); cout << n->name << " "; }
void levelorderTree(DirNode* r) {
    queue<DirNode*> q; q.push(r);
    while (!q.empty()) {
        int sz = q.size(); cout << "  ";
        while (sz--) { DirNode* c = q.front(); q.pop(); cout << c->name << "  "; for (auto k : c->kids) q.push(k); }
        cout << "\n";
    }
}

// ================= BST of file records (key = file name) =================
struct FileRec { string name; int sizeKB; };
struct BNode { FileRec f; BNode *l = nullptr, *r = nullptr; BNode(FileRec x) : f(x) {} };

BNode* bstInsert(BNode* n, FileRec f) {
    if (!n) return new BNode(f);
    if (f.name < n->f.name) n->l = bstInsert(n->l, f); else if (f.name > n->f.name) n->r = bstInsert(n->r, f);
    return n;
}
BNode* bstSearch(BNode* n, const string& k) {
    while (n && n->f.name != k) n = (k < n->f.name) ? n->l : n->r;
    return n;
}
BNode* bstMin(BNode* n) { while (n->l) n = n->l; return n; }
BNode* bstDelete(BNode* n, const string& k) {
    if (!n) return nullptr;
    if (k < n->f.name) n->l = bstDelete(n->l, k);
    else if (k > n->f.name) n->r = bstDelete(n->r, k);
    else {
        if (!n->l) { BNode* t = n->r; delete n; return t; }
        if (!n->r) { BNode* t = n->l; delete n; return t; }
        BNode* s = bstMin(n->r); n->f = s->f; n->r = bstDelete(n->r, s->f.name);
    }
    return n;
}
void pre(BNode* n)  { if (n) { cout << n->f.name << " "; pre(n->l); pre(n->r); } }
void in(BNode* n)   { if (n) { in(n->l); cout << n->f.name << " "; in(n->r); } }
void post(BNode* n) { if (n) { post(n->l); post(n->r); cout << n->f.name << " "; } }
void level(BNode* r) {
    queue<BNode*> q; if (r) q.push(r);
    while (!q.empty()) { BNode* c = q.front(); q.pop(); cout << c->f.name << " "; if (c->l) q.push(c->l); if (c->r) q.push(c->r); }
}

// ================= Binary max-heap for task scheduling =================
struct Task { string name; int priority; };
class MaxHeap {
    vector<Task> h;
public:
    void push(Task t) {
        h.push_back(t); int i = h.size() - 1;
        while (i > 0 && h[i].priority > h[(i-1)/2].priority) { swap(h[i], h[(i-1)/2]); i = (i-1)/2; }
    }
    bool pop(Task& t) {
        if (h.empty()) return false;
        t = h[0]; h[0] = h.back(); h.pop_back();
        int i = 0, n = h.size();
        while (true) {
            int l = 2*i+1, r = 2*i+2, b = i;
            if (l < n && h[l].priority > h[b].priority) b = l;
            if (r < n && h[r].priority > h[b].priority) b = r;
            if (b == i) break;
            swap(h[i], h[b]); i = b;
        }
        return true;
    }
};

int main() {
    DirNode* root = new DirNode("root", true, nullptr);
    BNode* files = nullptr;

    auto mkdir = [&](string p, string n) { cout << "mkdir " << n << " in " << p << " : " << (createNode(root, p, n, true) ? "ok" : "failed") << "\n"; };
    auto mkfile = [&](string p, string n, int kb) {
        bool ok = createNode(root, p, n, false);
        if (ok) files = bstInsert(files, {n, kb});
        cout << "create file " << n << " in " << p << " : " << (ok ? "ok" : "failed") << "\n";
    };

    cout << "=== Create folders and files ===\n";
    mkdir("root", "Documents"); mkdir("root", "Pictures"); mkdir("root", "Projects");
    mkdir("Projects", "CppLab");
    mkfile("Documents", "resume.docx", 120); mkfile("Documents", "notes.txt", 15);
    mkfile("Pictures", "photo1.jpg", 2400); mkfile("Pictures", "logo.png", 310);
    mkfile("CppLab", "main.cpp", 8); mkfile("CppLab", "tree.cpp", 12);
    mkfile("Documents", "notes.txt", 1);     // duplicate name

    cout << "\n=== Directory structure (Preorder display) ===\n";
    showTree(root, 0);
    cout << "\n=== Level-order display of directory tree ===\n";
    levelorderTree(root);
    cout << "\n=== Postorder display of directory tree ===\n  ";
    postorderTree(root); cout << "\n";

    cout << "\n=== Search ===\n";
    for (string s : {"tree.cpp", "CppLab", "missing.txt"}) {
        DirNode* n = findNode(root, s);
        cout << s << " : " << (n ? "found at " + pathOf(n) : string("not found")) << "\n";
    }
    BNode* r = bstSearch(files, "logo.png");
    cout << "BST file record search 'logo.png' : " << (r ? to_string(r->f.sizeKB) + " KB" : string("not found")) << "\n";

    cout << "\n=== BST traversals of file records ===\n";
    cout << "Preorder  : "; pre(files);  cout << "\n";
    cout << "Inorder   : "; in(files);   cout << "\n";
    cout << "Postorder : "; post(files); cout << "\n";
    cout << "Level-order: "; level(files); cout << "\n";

    cout << "\n=== Delete file 'notes.txt' and folder 'Pictures' ===\n";
    cout << "delete notes.txt : " << (deleteNode(root, "notes.txt") ? "ok" : "failed") << "\n";
    files = bstDelete(files, "notes.txt");
    files = bstDelete(files, "photo1.jpg"); files = bstDelete(files, "logo.png");   // files inside Pictures
    cout << "delete Pictures  : " << (deleteNode(root, "Pictures") ? "ok" : "failed") << "\n";
    showTree(root, 0);
    cout << "BST inorder now : "; in(files); cout << "\n";

    cout << "\n=== Task scheduling with Binary Heap (highest priority first) ===\n";
    MaxHeap tasks;
    tasks.push({"Open recent file", 2}); tasks.push({"Antivirus scan", 5}); tasks.push({"Backup documents", 3});
    tasks.push({"System update", 4}); tasks.push({"Clean temp files", 1});
    Task t;
    while (tasks.pop(t)) cout << "Running: " << t.name << " (priority " << t.priority << ")\n";
    return 0;
}
