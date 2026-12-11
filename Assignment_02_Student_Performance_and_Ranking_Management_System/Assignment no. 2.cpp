#include <iostream>
#include <iomanip>
using namespace std;

const int MAX = 50;
struct Student { int roll; string name, program; float marks; };
Student s[MAX];
int n = 0;

int linearSearch(int roll) {
    for (int i = 0; i < n; i++) if (s[i].roll == roll) return i;
    return -1;
}
bool addStudent(int roll, string name, string prog, float marks) {
    if (n == MAX || linearSearch(roll) != -1) return false;
    s[n++] = {roll, name, prog, marks};
    return true;
}
bool updateStudent(int roll, string name, string prog, float marks) {
    int i = linearSearch(roll);
    if (i == -1) return false;
    s[i].name = name; s[i].program = prog; s[i].marks = marks;
    return true;
}
bool deleteStudent(int roll) {
    int i = linearSearch(roll);
    if (i == -1) return false;
    for (int j = i; j < n - 1; j++) s[j] = s[j + 1];   // shift left
    n--;
    return true;
}
void display(const string& title) {
    cout << "\n--- " << title << " ---\n";
    cout << left << setw(6) << "Roll" << setw(14) << "Name" << setw(12) << "Program" << "Marks\n";
    for (int i = 0; i < n; i++)
        cout << left << setw(6) << s[i].roll << setw(14) << s[i].name << setw(12) << s[i].program << s[i].marks << "\n";
}
// Bubble sort by Roll Number (ascending)
void bubbleSortByRoll() {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (s[j].roll > s[j + 1].roll) swap(s[j], s[j + 1]);
}
// Selection sort by Name (ascending)
void selectionSortByName() {
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) if (s[j].name < s[m].name) m = j;
        swap(s[i], s[m]);
    }
}
// Insertion sort by Total Marks (descending)
void insertionSortByMarksDesc() {
    for (int i = 1; i < n; i++) {
        Student key = s[i];
        int j = i - 1;
        while (j >= 0 && s[j].marks < key.marks) { s[j + 1] = s[j]; j--; }
        s[j + 1] = key;
    }
}
// Binary search (array must be sorted by roll)
int binarySearch(int roll) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (s[mid].roll == roll) return mid;
        if (s[mid].roll < roll) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}
void meritList() {
    insertionSortByMarksDesc();
    cout << "\n--- MERIT LIST ---\n";
    cout << left << setw(6) << "Rank" << setw(6) << "Roll" << setw(14) << "Name" << "Marks\n";
    for (int i = 0; i < n; i++)
        cout << left << setw(6) << i + 1 << setw(6) << s[i].roll << setw(14) << s[i].name << s[i].marks << "\n";
}

int main() {
    addStudent(31, "Rohan", "B.Tech AI", 78.5);
    addStudent(12, "Anjali", "B.Tech AI", 91.0);
    addStudent(45, "Kunal", "B.Tech CSE", 66.0);
    addStudent(7,  "Sneha", "B.Tech AI", 85.25);
    addStudent(23, "Bhavesh", "B.Tech CSE", 72.0);
    cout << "Duplicate roll 12 added? " << (addStudent(12, "X", "Y", 1) ? "yes" : "no (rejected)") << "\n";
    display("Records after adding");

    cout << "\nUpdate roll 45 -> marks 74.5 : " << (updateStudent(45, "Kunal", "B.Tech CSE", 74.5) ? "done" : "not found") << "\n";
    cout << "Delete roll 23 : " << (deleteStudent(23) ? "done" : "not found") << "\n";
    display("Records after update and delete");

    cout << "\nLinear search roll 31 : ";
    int i = linearSearch(31);
    if (i != -1) cout << s[i].name << " (" << s[i].program << "), marks " << s[i].marks << "\n";

    bubbleSortByRoll();
    display("Sorted by Roll Number (Bubble Sort)");
    int b = binarySearch(45);
    cout << "Binary search roll 45 : " << (b != -1 ? s[b].name : string("not found")) << "\n";
    cout << "Binary search roll 99 : " << (binarySearch(99) != -1 ? "found" : "not found") << "\n";

    selectionSortByName();
    display("Sorted by Name (Selection Sort)");

    meritList();   // Insertion sort by marks descending
    return 0;
}
