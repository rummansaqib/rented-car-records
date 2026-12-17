// Rented Car Records System — console application
// Author: Rumman Saqib
// Keeps records of cars, customers and rentals in text files.
// Features: add car, list cars, rent a car, return a car (with bill), rental history, search.

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

struct Car {
    string plate, model;
    int year = 0;
    double ratePerDay = 0;
    bool available = true;
};

struct Rental {
    int id = 0;
    string plate, customer, phone;
    int days = 0;
    double amount = 0;
    bool returned = false;
};

vector<Car> cars;
vector<Rental> rentals;

vector<string> split(const string& s, char d) {
    vector<string> out; string f; stringstream ss(s);
    while (getline(ss, f, d)) out.push_back(f);
    return out;
}

void load() {
    ifstream c("cars.txt"); string line;
    while (getline(c, line)) {
        auto f = split(line, '|');
        if (f.size() == 5) cars.push_back({f[0], f[1], stoi(f[2]), stod(f[3]), f[4] == "1"});
    }
    ifstream r("rentals.txt");
    while (getline(r, line)) {
        auto f = split(line, '|');
        if (f.size() == 7) rentals.push_back({stoi(f[0]), f[1], f[2], f[3], stoi(f[4]), stod(f[5]), f[6] == "1"});
    }
}

void save() {
    ofstream c("cars.txt");
    for (auto& x : cars) c << x.plate << '|' << x.model << '|' << x.year << '|' << x.ratePerDay << '|' << x.available << '\n';
    ofstream r("rentals.txt");
    for (auto& x : rentals) r << x.id << '|' << x.plate << '|' << x.customer << '|' << x.phone << '|' << x.days << '|' << x.amount << '|' << x.returned << '\n';
}

Car* findCar(const string& plate) {
    for (auto& c : cars) if (c.plate == plate) return &c;
    return nullptr;
}

string upper(string s) { transform(s.begin(), s.end(), s.begin(), ::toupper); return s; }

int readInt(const string& p) {
    int v; while (true) { cout << p; if (cin >> v) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return v; }
        cout << "Please enter a number.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
}
string readLine(const string& p) { string s; cout << p; getline(cin, s); return s; }

void addCar() {
    Car c;
    c.plate = upper(readLine("Number plate: "));
    if (findCar(c.plate)) { cout << "A car with that plate already exists.\n"; return; }
    c.model = readLine("Model: ");
    c.year = readInt("Year: ");
    c.ratePerDay = readInt("Rent per day (Rs): ");
    cars.push_back(c); save();
    cout << "Car added.\n";
}

void listCars() {
    if (cars.empty()) { cout << "No cars in the fleet yet.\n"; return; }
    cout << left << setw(12) << "Plate" << setw(20) << "Model" << setw(6) << "Year" << right << setw(10) << "Rs/day" << "  Status\n";
    cout << string(60, '-') << "\n";
    for (auto& c : cars)
        cout << left << setw(12) << c.plate << setw(20) << c.model << setw(6) << c.year << right << setw(10)
             << fixed << setprecision(0) << c.ratePerDay << "  " << (c.available ? "Available" : "Rented") << "\n";
}

void rentCar() {
    Car* c = findCar(upper(readLine("Number plate: ")));
    if (!c) { cout << "Car not found.\n"; return; }
    if (!c->available) { cout << "That car is already rented.\n"; return; }
    Rental r;
    r.id = rentals.empty() ? 1 : rentals.back().id + 1;
    r.plate = c->plate;
    r.customer = readLine("Customer name: ");
    r.phone = readLine("Phone: ");
    r.days = readInt("Number of days: ");
    if (r.days <= 0) { cout << "Days must be at least 1.\n"; return; }
    r.amount = r.days * c->ratePerDay;
    c->available = false;
    rentals.push_back(r); save();
    cout << "Rental #" << r.id << " created. Estimated bill: Rs " << fixed << setprecision(0) << r.amount << "\n";
}

void returnCar() {
    string plate = upper(readLine("Number plate: "));
    for (auto& r : rentals) {
        if (r.plate == plate && !r.returned) {
            int actual = readInt("Days actually used: ");
            Car* c = findCar(plate);
            double rate = c ? c->ratePerDay : r.amount / max(1, r.days);
            double bill = actual * rate;
            if (actual > r.days) bill += (actual - r.days) * rate * 0.2;  // 20% late fee on extra days
            r.days = actual; r.amount = bill; r.returned = true;
            if (c) c->available = true;
            save();
            cout << "\n----- RECEIPT -----\nRental #" << r.id << "\nCustomer: " << r.customer << "\nCar: " << plate
                 << "\nDays: " << actual << "\nTotal: Rs " << fixed << setprecision(0) << bill << "\n-------------------\n";
            return;
        }
    }
    cout << "No active rental found for that car.\n";
}

void history() {
    if (rentals.empty()) { cout << "No rentals yet.\n"; return; }
    cout << left << setw(5) << "#" << setw(12) << "Plate" << setw(18) << "Customer" << setw(6) << "Days" << right << setw(10) << "Amount" << "  Status\n";
    cout << string(62, '-') << "\n";
    for (auto& r : rentals)
        cout << left << setw(5) << r.id << setw(12) << r.plate << setw(18) << r.customer << setw(6) << r.days
             << right << setw(10) << fixed << setprecision(0) << r.amount << "  " << (r.returned ? "Returned" : "Active") << "\n";
}

void search() {
    string q = upper(readLine("Search by plate or customer name: "));
    bool found = false;
    for (auto& r : rentals) {
        if (upper(r.plate).find(q) != string::npos || upper(r.customer).find(q) != string::npos) {
            cout << "#" << r.id << "  " << r.plate << "  " << r.customer << "  " << r.phone << "  " << r.days << " days  Rs "
                 << fixed << setprecision(0) << r.amount << (r.returned ? "  Returned\n" : "  Active\n");
            found = true;
        }
    }
    if (!found) cout << "No matching records.\n";
}

int main() {
    load();
    while (true) {
        cout << "\n===== RENTED CAR RECORDS =====\n1. Add car\n2. List cars\n3. Rent a car\n4. Return a car\n5. Rental history\n6. Search records\n0. Exit\n";
        int ch = readInt("Choose an option: ");
        if (ch == 0) { cout << "Goodbye!\n"; break; }
        if (ch == 1) addCar(); else if (ch == 2) listCars(); else if (ch == 3) rentCar();
        else if (ch == 4) returnCar(); else if (ch == 5) history(); else if (ch == 6) search();
        else cout << "Invalid option.\n";
    }
}
