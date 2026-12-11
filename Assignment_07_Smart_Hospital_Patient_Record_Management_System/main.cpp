#include <iostream>
#include <iomanip>
using namespace std;

struct Patient { int id; string name; int age; string disease; Patient* next; };

// ---------- Singly linked list of patients ----------
class PatientList {
    Patient *head = nullptr, *tail = nullptr;
    int count = 0;
public:
    Patient* append(int id, string name, int age, string disease) {
        Patient* p = new Patient{id, name, age, disease, nullptr};
        if (!head) head = tail = p; else { tail->next = p; tail = p; }
        count++;
        return p;
    }
    bool remove(int id) {
        Patient *cur = head, *prev = nullptr;
        while (cur && cur->id != id) { prev = cur; cur = cur->next; }
        if (!cur) return false;
        if (prev) prev->next = cur->next; else head = cur->next;
        if (cur == tail) tail = prev;
        delete cur; count--;
        return true;
    }
    void display() const {
        cout << left << setw(8) << "ID" << setw(12) << "Name" << setw(6) << "Age" << "Disease\n";
        for (Patient* p = head; p; p = p->next)
            cout << left << setw(8) << p->id << setw(12) << p->name << setw(6) << p->age << p->disease << "\n";
        cout << "Total patients admitted: " << count << "\n";
    }
};

// ---------- Hash table with separate chaining ----------
struct ChainNode { Patient* p; ChainNode* next; };

class HashTable {
    static const int SIZE = 7;
    ChainNode* table[SIZE] = {nullptr};
    int hash(int id) const { return id % SIZE; }
public:
    void insert(Patient* p) {
        int h = hash(p->id);
        if (table[h]) cout << "  [collision] ID " << p->id << " hashes to bucket " << h << " (already occupied) -> chained\n";
        table[h] = new ChainNode{p, table[h]};           // insert at head of chain
    }
    Patient* find(int id, int& steps) const {
        steps = 0;
        for (ChainNode* c = table[hash(id)]; c; c = c->next) { steps++; if (c->p->id == id) return c->p; }
        return nullptr;
    }
    bool remove(int id) {
        int h = hash(id);
        ChainNode *c = table[h], *prev = nullptr;
        while (c && c->p->id != id) { prev = c; c = c->next; }
        if (!c) return false;
        if (prev) prev->next = c->next; else table[h] = c->next;
        delete c; return true;
    }
    void show() const {
        for (int i = 0; i < SIZE; i++) {
            cout << "  bucket " << i << ": ";
            if (!table[i]) cout << "empty";
            for (ChainNode* c = table[i]; c; c = c->next) cout << "[" << c->p->id << "]" << (c->next ? " -> " : "");
            cout << "\n";
        }
    }
};

PatientList records; HashTable index;

void registerPatient(int id, string name, int age, string disease) {
    int s; 
    if (index.find(id, s)) { cout << "Patient ID " << id << " already registered.\n"; return; }
    Patient* p = records.append(id, name, age, disease);
    index.insert(p);
    cout << "Registered patient " << id << " (" << name << ")\n";
}
void updatePatient(int id, int age, string disease) {
    int s; Patient* p = index.find(id, s);
    if (!p) { cout << "Update failed: patient " << id << " not found.\n"; return; }
    p->age = age; p->disease = disease;
    cout << "Updated patient " << id << " -> age " << age << ", " << disease << "\n";
}
void dischargePatient(int id) {
    if (index.remove(id) && records.remove(id)) cout << "Discharged patient " << id << "\n";
    else cout << "Discharge failed: patient " << id << " not found.\n";
}
void search(int id) {
    int s; Patient* p = index.find(id, s);
    if (p) cout << "Found " << id << ": " << p->name << ", " << p->age << " yrs, " << p->disease << "  (" << s << " step(s) in chain)\n";
    else cout << "Patient " << id << " not found (" << s << " step(s))\n";
}

int main() {
    cout << "=== Registering patients (table size = 7, hash = ID % 7) ===\n";
    registerPatient(101, "Ravi Kumar", 45, "Diabetes");
    registerPatient(108, "Sita Devi", 60, "Hypertension");   // 101 and 108 collide (both bucket 3)
    registerPatient(115, "Arjun Rao", 33, "Fracture");        // also bucket 3
    registerPatient(102, "Fatima Khan", 28, "Fever");
    registerPatient(110, "John Mathew", 52, "Asthma");
    registerPatient(101, "Duplicate", 1, "None");

    cout << "\n=== All patient records (linked list traversal) ===\n";
    records.display();
    cout << "\n=== Hash table structure ===\n";
    index.show();

    cout << "\n=== Quick retrieval using hash table ===\n";
    search(115); search(102); search(999);

    cout << "\n=== Update ===\n";
    updatePatient(108, 61, "Hypertension + Diabetes");
    updatePatient(555, 20, "Cold");

    cout << "\n=== Discharge patients 108 and 777 ===\n";
    dischargePatient(108);
    dischargePatient(777);

    cout << "\n=== Records after discharge ===\n";
    records.display();
    index.show();
    return 0;
}
