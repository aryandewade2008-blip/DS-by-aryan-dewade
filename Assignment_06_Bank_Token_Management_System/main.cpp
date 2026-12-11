#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

struct Token { int no; string name, category; int priority; int seq; };   // priority 1 = senior / differently-abled

class Queue {                                      // FIFO queue (circular array)
    static const int N = 30;
    Token a[N]; int front = 0, cnt = 0;
public:
    bool enqueue(const Token& t) { if (cnt == N) return false; a[(front + cnt) % N] = t; cnt++; return true; }
    bool dequeue(Token& t)       { if (!cnt) return false; t = a[front]; front = (front + 1) % N; cnt--; return true; }
    bool empty() const { return cnt == 0; }
    int size() const { return cnt; }
};

class PriorityQueue {                              // binary heap: higher priority first, then earlier token
    vector<Token> h;
    bool higher(const Token& x, const Token& y) const { return x.priority > y.priority || (x.priority == y.priority && x.seq < y.seq); }
public:
    void push(const Token& t) {
        h.push_back(t); int i = h.size() - 1;
        while (i > 0 && higher(h[i], h[(i-1)/2])) { swap(h[i], h[(i-1)/2]); i = (i-1)/2; }
    }
    bool pop(Token& t) {
        if (h.empty()) return false;
        t = h[0]; h[0] = h.back(); h.pop_back();
        int i = 0, n = h.size();
        while (true) {
            int l = 2*i+1, r = 2*i+2, b = i;
            if (l < n && higher(h[l], h[b])) b = l;
            if (r < n && higher(h[r], h[b])) b = r;
            if (b == i) break;
            swap(h[i], h[b]); i = b;
        }
        return true;
    }
    bool empty() const { return h.empty(); }
    int size() const { return h.size(); }
};

class Stack {
    Token a[100]; int top = -1;
public:
    void push(const Token& t) { a[++top] = t; }
    bool pop(Token& t) { if (top < 0) return false; t = a[top--]; return true; }
    void show(int k) const {
        for (int i = top, c = 0; i >= 0 && c < k; i--, c++)
            cout << "  T-" << setw(3) << setfill('0') << a[i].no << setfill(' ') << " " << a[i].name << " (" << a[i].category << ")\n";
    }
};

int nextToken = 1, seqNo = 0;
Queue regularQ; PriorityQueue priorityQ; Stack history;

void issue(string name, string category) {
    int pr = (category == "Regular") ? 0 : 1;
    Token t{nextToken++, name, category, pr, seqNo++};
    if (pr) priorityQ.push(t); else regularQ.enqueue(t);
    cout << "Issued token T-" << setw(3) << setfill('0') << t.no << setfill(' ') << " to " << name << " [" << category << "]"
         << (pr ? " -> priority line" : " -> regular line") << "\n";
}
void serveNext(int counter) {
    Token t;
    if (!priorityQ.empty()) priorityQ.pop(t);
    else if (!regularQ.empty()) regularQ.dequeue(t);
    else { cout << "Counter " << counter << ": no customers waiting\n"; return; }
    cout << "Counter " << counter << " serving T-" << setw(3) << setfill('0') << t.no << setfill(' ') << " " << t.name << " [" << t.category << "]\n";
    history.push(t);
}

int main() {
    cout << "=== Customers arrive ===\n";
    issue("Ramesh",  "Regular");
    issue("Sunita",  "Regular");
    issue("Mr. Joshi", "Senior Citizen");
    issue("Karan",   "Regular");
    issue("Meena",   "Differently-abled");
    issue("Faisal",  "Regular");

    cout << "\n=== Counters start serving ===\n";
    serveNext(1); serveNext(2); serveNext(1);

    cout << "\n=== New arrivals while others wait ===\n";
    issue("Mrs. Deshpande", "Senior Citizen");
    issue("Nikhil", "Regular");

    cout << "\n=== Serving continues ===\n";
    for (int i = 0; i < 6; i++) serveNext(i % 2 + 1);

    cout << "\n=== Recently served customers (Stack, latest first, last 4) ===\n";
    history.show(4);
    return 0;
}
