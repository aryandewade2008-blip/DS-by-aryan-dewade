#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

struct Student { int roll; string name, branch; vector<string> courses; Student* next; };

class StudentList {
    Student *head = nullptr, *tail = nullptr; int count = 0;
public:
    Student* append(int roll, string name, string branch) {
        Student* s = new Student{roll, name, branch, {}, nullptr};
        if (!head) head = tail = s; else { tail->next = s; tail = s; }
        count++; return s;
    }
    bool remove(int roll) {
        Student *c = head, *prev = nullptr;
        while (c && c->roll != roll) { prev = c; c = c->next; }
        if (!c) return false;
        if (prev) prev->next = c->next; else head = c->next;
        if (c == tail) tail = prev;
        delete c; count--; return true;
    }
    void display() const {
        cout << left << setw(8) << "Roll" << setw(14) << "Name" << setw(10) << "Branch" << "Courses\n";
        for (Student* s = head; s; s = s->next) {
            cout << left << setw(8) << s->roll << setw(14) << s->name << setw(10) << s->branch;
            if (s->courses.empty()) cout << "-";
            for (size_t i = 0; i < s->courses.size(); i++) cout << s->courses[i] << (i + 1 < s->courses.size() ? ", " : "");
            cout << "\n";
        }
        cout << "Total students: " << count << "\n";
    }
};

struct ChainNode { Student* s; ChainNode* next; };
class HashTable {
    static const int SIZE = 5;
    ChainNode* t[SIZE] = {nullptr};
    int hash(int roll) const { return roll % SIZE; }
public:
    void insert(Student* s) {
        int h = hash(s->roll);
        if (t[h]) cout << "  [collision] Roll " << s->roll << " -> bucket " << h << " already used, chaining\n";
        t[h] = new ChainNode{s, t[h]};
    }
    Student* find(int roll, int& steps) const {
        steps = 0;
        for (ChainNode* c = t[hash(roll)]; c; c = c->next) { steps++; if (c->s->roll == roll) return c->s; }
        return nullptr;
    }
    bool remove(int roll) {
        int h = hash(roll); ChainNode *c = t[h], *prev = nullptr;
        while (c && c->s->roll != roll) { prev = c; c = c->next; }
        if (!c) return false;
        if (prev) prev->next = c->next; else t[h] = c->next;
        delete c; return true;
    }
    void show() const {
        for (int i = 0; i < SIZE; i++) {
            cout << "  bucket " << i << ": ";
            if (!t[i]) cout << "empty";
            for (ChainNode* c = t[i]; c; c = c->next) cout << "[" << c->s->roll << "]" << (c->next ? " -> " : "");
            cout << "\n";
        }
    }
};

StudentList list; HashTable ht;

void registerStudent(int roll, string name, string branch) {
    int st; if (ht.find(roll, st)) { cout << "Roll " << roll << " already registered.\n"; return; }
    ht.insert(list.append(roll, name, branch));
    cout << "Registered " << name << " (Roll " << roll << ")\n";
}
void updateStudent(int roll, string name, string branch) {
    int st; Student* s = ht.find(roll, st);
    if (!s) { cout << "Update failed: roll " << roll << " not found.\n"; return; }
    s->name = name; s->branch = branch;
    cout << "Updated roll " << roll << " -> " << name << ", " << branch << "\n";
}
void enroll(int roll, string course) {
    int st; Student* s = ht.find(roll, st);
    if (!s) { cout << "Enroll failed: roll " << roll << " not found.\n"; return; }
    for (auto& c : s->courses) if (c == course) { cout << s->name << " is already enrolled in " << course << ".\n"; return; }
    s->courses.push_back(course);
    cout << s->name << " enrolled in " << course << "\n";
}
void withdraw(int roll, string course) {
    int st; Student* s = ht.find(roll, st);
    if (!s) { cout << "Withdraw failed: roll " << roll << " not found.\n"; return; }
    for (size_t i = 0; i < s->courses.size(); i++)
        if (s->courses[i] == course) { s->courses.erase(s->courses.begin() + i); cout << s->name << " withdrew from " << course << "\n"; return; }
    cout << s->name << " is not enrolled in " << course << ".\n";
}
void removeStudent(int roll) {
    if (ht.remove(roll) && list.remove(roll)) cout << "Removed student record " << roll << "\n";
    else cout << "Remove failed: roll " << roll << " not found.\n";
}

int main() {
    cout << "=== Registrations (table size 5, hash = Roll % 5) ===\n";
    registerStudent(2301, "Aarav",  "AI");
    registerStudent(2306, "Diya",   "AI");     // 2301 and 2306 collide
    registerStudent(2312, "Kabir",  "CSE");
    registerStudent(2311, "Ishita", "ECE");    // collides with 2301, 2306
    registerStudent(2304, "Manav",  "CSE");
    registerStudent(2301, "Duplicate", "X");

    cout << "\n=== Course enrollment ===\n";
    enroll(2301, "Data Structures"); enroll(2301, "Machine Learning"); enroll(2306, "Data Structures");
    enroll(2312, "Operating Systems"); enroll(2311, "Signals"); enroll(2301, "Data Structures"); enroll(9999, "Maths");

    cout << "\n=== Update student ===\n";
    updateStudent(2312, "Kabir Sharma", "AI");

    cout << "\n=== Withdraw from course ===\n";
    withdraw(2301, "Machine Learning"); withdraw(2306, "Maths");

    cout << "\n=== Student records ===\n";
    list.display();
    cout << "\n=== Hash table (chaining) ===\n";
    ht.show();

    cout << "\n=== Quick retrieval by Roll Number ===\n";
    int st; Student* s = ht.find(2311, st);
    if (s) cout << "Roll 2311 -> " << s->name << ", " << s->branch << " (" << st << " step(s) in chain)\n";

    cout << "\n=== Remove student record 2306 ===\n";
    removeStudent(2306); removeStudent(1234);
    list.display();
    ht.show();
    return 0;
}
