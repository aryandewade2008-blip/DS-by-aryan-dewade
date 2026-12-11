#include <iostream>
#include <iomanip>
using namespace std;

const int MAX = 100;
struct Product { int id; string name, category; double price; int qty; string expiry; };  // expiry as YYYY-MM-DD
Product p[MAX];
int n = 0;

int linearSearchByName(const string& nm) {
    for (int i = 0; i < n; i++) if (p[i].name == nm) return i;
    return -1;
}
int findIndex(int id) { for (int i = 0; i < n; i++) if (p[i].id == id) return i; return -1; }

bool addProduct(Product x) {
    if (n == MAX || findIndex(x.id) != -1) return false;
    p[n++] = x; return true;
}
bool updateProduct(int id, double price, int qty) {
    int i = findIndex(id);
    if (i == -1) return false;
    p[i].price = price; p[i].qty = qty; return true;
}
bool deleteProduct(int id) {
    int i = findIndex(id);
    if (i == -1) return false;
    for (int j = i; j < n - 1; j++) p[j] = p[j + 1];
    n--; return true;
}
void display(const string& title) {
    cout << "\n--- " << title << " ---\n";
    cout << left << setw(6) << "ID" << setw(12) << "Name" << setw(12) << "Category"
         << setw(9) << "Price" << setw(6) << "Qty" << "Expiry\n";
    for (int i = 0; i < n; i++)
        cout << left << setw(6) << p[i].id << setw(12) << p[i].name << setw(12) << p[i].category
             << setw(9) << fixed << setprecision(2) << p[i].price << setw(6) << p[i].qty << p[i].expiry << "\n";
}
void insertionSortById() {
    for (int i = 1; i < n; i++) {
        Product k = p[i]; int j = i - 1;
        while (j >= 0 && p[j].id > k.id) { p[j + 1] = p[j]; j--; }
        p[j + 1] = k;
    }
}
int binarySearchById(int id) {          // requires array sorted by id
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (p[mid].id == id) return mid;
        if (p[mid].id < id) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}
void bubbleSortByPrice() {              // ascending
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (p[j].price > p[j + 1].price) swap(p[j], p[j + 1]);
}
void selectionSortByQty() {             // ascending (low stock first)
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) if (p[j].qty < p[m].qty) m = j;
        swap(p[i], p[m]);
    }
}
void insertionSortByExpiry() {          // earliest expiry first
    for (int i = 1; i < n; i++) {
        Product k = p[i]; int j = i - 1;
        while (j >= 0 && p[j].expiry > k.expiry) { p[j + 1] = p[j]; j--; }
        p[j + 1] = k;
    }
}

int main() {
    addProduct({203, "Milk",   "Dairy",     56.00, 40, "2026-12-20"});
    addProduct({101, "Rice",   "Grains",    72.50, 120, "2027-08-15"});
    addProduct({150, "Butter", "Dairy",    285.00, 15, "2027-01-10"});
    addProduct({310, "Apple",  "Fruits",   180.00, 60, "2026-12-18"});
    addProduct({122, "Biscuit","Snacks",    30.00, 200, "2027-03-01"});
    addProduct({275, "Yogurt", "Dairy",     45.00, 8, "2026-12-14"});
    cout << "Duplicate ID 101 added? " << (addProduct({101, "X", "Y", 1, 1, "2030-01-01"}) ? "yes" : "no (rejected)") << "\n";
    display("Inventory after adding products");

    cout << "\nUpdate ID 150 -> price 299.00, qty 25 : " << (updateProduct(150, 299.00, 25) ? "done" : "not found") << "\n";
    cout << "Delete ID 122 : " << (deleteProduct(122) ? "done" : "not found") << "\n";
    display("Inventory after update and delete");

    cout << "\nLinear search by name 'Apple' : ";
    int i = linearSearchByName("Apple");
    if (i != -1) cout << "ID " << p[i].id << ", Rs." << p[i].price << ", qty " << p[i].qty << "\n";

    insertionSortById();
    display("Sorted by Product ID (Insertion Sort)");
    int b = binarySearchById(275);
    cout << "Binary search ID 275 : " << (b != -1 ? p[b].name : string("not found")) << "\n";
    cout << "Binary search ID 999 : " << (binarySearchById(999) != -1 ? "found" : "not found") << "\n";

    bubbleSortByPrice();
    display("Sorted by Price (Bubble Sort)");
    selectionSortByQty();
    display("Sorted by Quantity (Selection Sort)");
    insertionSortByExpiry();
    display("Sorted by Expiry Date (Insertion Sort) - sell earliest first");
    return 0;
}
