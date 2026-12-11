#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <cstdio>
#include <utility>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
#include "Flight.h"
#include "Passenger.h"
#include "Reservation.h"
#include "Admin.h"
using namespace std;

const string FLIGHTS = "flights.txt", PASSENGERS = "passengers.txt", RESERVATIONS = "reservations.txt";
vector<Flight> flights;
vector<Passenger> passengers;
vector<Reservation> reservations;

// Each record occupies one line. Quoted strings support spaces in names and cities.
template<class T> vector<T> load(const string& path) {
    ifstream in(path);
    if (!in) throw runtime_error("Cannot open " + path + ". Run from the project folder.");
    vector<T> result;
    string line;
    int lineNo = 0;
    while (getline(in, line)) {
        ++lineNo;
        if (line.find_first_not_of(" \t\r") == string::npos) continue;
        istringstream row(line);
        T item;
        if (!(row >> item)) throw runtime_error("Invalid record in " + path + ":" + to_string(lineNo));
        row >> ws;
        if (!row.eof()) throw runtime_error("Extra data in " + path + ":" + to_string(lineNo));
        result.push_back(item);
    }
    if (in.bad()) throw runtime_error("Read failed: " + path);
    return result;
}

// Write to a temporary file first to avoid truncating the existing records on write failure.
template<class T> void save(const string& path, const vector<T>& data) {
    const string temp = path + ".tmp";
    ofstream out(temp, ios::trunc);
    if (!out) throw runtime_error("Cannot write " + temp);
    for (const auto& item : data) out << item << '\n';
    out.close();
    if (!out) { std::remove(temp.c_str()); throw runtime_error("Write failed: " + path); }
#ifdef _WIN32
    // Windows rename cannot always overwrite an existing file; use the system API.
    bool replaced = MoveFileExA(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING) != 0;
#else
    bool replaced = std::rename(temp.c_str(), path.c_str()) == 0;
#endif
    if (!replaced) { std::remove(temp.c_str()); throw runtime_error("Could not replace " + path); }
}

string input(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) throw runtime_error("Input closed.");
    auto first = s.find_first_not_of(" \t\r");
    if (first == string::npos) return "";
    return s.substr(first, s.find_last_not_of(" \t\r") - first + 1);
}
string required(const string& prompt) {
    while (true) {
        string s = input(prompt);
        if (!s.empty()) return s;
        cout << "Please enter a value.\n";
    }
}
int number(const string& prompt, int low, int high) {
    while (true) {
        istringstream in(input(prompt));
        int n; char extra;
        if (in >> n && !(in >> extra) && n >= low && n <= high) return n;
        cout << "Enter a whole number from " << low << " to " << high << ".\n";
    }
}
string upper(string s) {
    for (char& c : s) c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    return s;
}
Flight* findFlight(const string& code) {
    for (auto& f : flights) if (upper(f.number) == upper(code)) return &f;
    return nullptr;
}
Reservation* findReservation(int id) {
    for (auto& r : reservations) if (r.id == id) return &r;
    return nullptr;
}
const Passenger* findPassenger(int id) {
    for (const auto& p : passengers) if (p.id == id) return &p;
    return nullptr;
}
bool occupied(const string& code, int seat) {
    for (const auto& r : reservations) if (r.active && r.flight == code && r.seat == seat) return true;
    return false;
}
int available(const Flight& f) {
    int used = 0;
    for (const auto& r : reservations) if (r.active && r.flight == f.number) ++used;
    return f.seats - used;
}
string seatName(int seat) {
    return to_string((seat-1)/6 + 1) + char('A' + (seat-1)%6);
}
void heading(const string& name) {
    cout << "\n============================================================\n"
         << "  " << name << "\n============================================================\n";
}
void displayFlights(const string& from = "", const string& to = "") {
    heading("AVAILABLE FLIGHTS (DEMO SCHEDULE)");
    cout << left << setw(10) << "Flight" << setw(18) << "From" << setw(18) << "To"
         << setw(19) << "Departure" << setw(10) << "Free" << "Fare (PKR)\n";
    bool found = false;
    for (const auto& f : flights) {
        if (!from.empty() && upper(f.from) != upper(from)) continue;
        if (!to.empty() && upper(f.to) != upper(to)) continue;
        found = true;
        cout << left << setw(10) << f.number << setw(18) << f.from << setw(18) << f.to
             << setw(19) << f.departure << setw(10) << available(f) << f.price << '\n';
    }
    if (!found) cout << "No matching flights.\n";
}
void searchFlight() {
    string from = input("Departure city (blank for any): ");
    string to = input("Arrival city (blank for any): ");
    displayFlights(from, to);
}
void displaySeats(const Flight& f) {
    heading("SEAT MAP - " + f.number);
    cout << "[XX] = booked; numbers are selectable seat IDs.\n";
    for (int i = 1; i <= f.seats; ++i) {
        if (occupied(f.number, i)) cout << "[XX] ";
        else cout << '[' << right << setw(2) << i << "] ";
        if (i%6 == 3) cout << "   ";
        if (i%6 == 0) cout << '\n';
    }
    cout << '\n';
}
void printTicket(const Reservation& r) {
    const Passenger* p = findPassenger(r.passengerId);
    heading("SKYLINE AIRLINES - E-TICKET (SIMULATION)");
    cout << "Booking ID : " << r.id << '\n'
         << "Passenger  : " << (p ? p->name : "Unknown") << '\n'
         << "Flight     : " << r.flight << '\n'
         << "Route      : " << r.from << " -> " << r.to << '\n'
         << "Departure  : " << r.departure << '\n'
         << "Seat       : " << seatName(r.seat) << " (ID " << r.seat << ")\n"
         << "Class      : " << r.travelClass << '\n'
         << "Fare       : PKR " << r.fare << '\n'
         << "Status     : " << (r.active ? "CONFIRMED" : "CANCELLED") << '\n';
}
void bookTicket() {
    displayFlights();
    Flight* f = findFlight(required("Flight number: "));
    if (!f) { cout << "Flight not found.\n"; return; }
    if (available(*f) <= 0) { cout << "Flight is full.\n"; return; }
    displaySeats(*f);
    int seat = number("Seat ID (0 to go back): ", 0, f->seats);
    if (!seat) return;
    if (occupied(f->number, seat)) { cout << "Seat already booked.\n"; return; }
    Passenger p;
    p.id = 1;
    for (const auto& old : passengers) p.id = max(p.id, old.id + 1);
    p.name = required("Passenger name (use fictional data): ");
    p.age = number("Passenger age: ", 0, 120);
    int cls = number("1. Economy  2. Business (double fare): ", 1, 2);
    Reservation r;
    r.id = 1001;
    for (const auto& old : reservations) r.id = max(r.id, old.id + 1);
    r.passengerId = p.id; r.flight = f->number; r.from = f->from; r.to = f->to;
    r.departure = f->departure; r.seat = seat;
    r.travelClass = cls == 1 ? "Economy" : "Business";
    r.fare = f->price * cls;
    cout << "Total: PKR " << r.fare << " (simulated payment only)\n";
    if (upper(input("Confirm booking? (Y/N): ")) != "Y") { cout << "Booking aborted.\n"; return; }
    auto newPassengers = passengers;
    auto newReservations = reservations;
    newPassengers.push_back(p); newReservations.push_back(r);
    save(PASSENGERS, newPassengers);
    try { save(RESERVATIONS, newReservations); }
    catch (...) {
        // Roll back the passenger record if the second save fails, when possible.
        try { save(PASSENGERS, passengers); } catch (...) { cerr << "Passenger rollback failed. Restart before continuing.\n"; }
        throw;
    }
    passengers = move(newPassengers); reservations = move(newReservations);
    cout << "Ticket booked successfully!\n";
    printTicket(r);
}
void viewReservation() {
    Reservation* r = findReservation(number("Booking ID: ", 1, 2147483647));
    if (r) printTicket(*r); else cout << "Reservation not found.\n";
}
void cancelTicket() {
    Reservation* r = findReservation(number("Booking ID: ", 1, 2147483647));
    if (!r || !r->active) { cout << "No active reservation found.\n"; return; }
    printTicket(*r);
    if (upper(input("Cancel this ticket? (Y/N): ")) != "Y") return;
    r->active = false;
    try { save(RESERVATIONS, reservations); } catch (...) { r->active = true; throw; }
    cout << "Ticket cancelled. Seat released; simulated fare removed from revenue.\n";
}
void addFlight() {
    Flight f;
    f.number = upper(required("New flight number: "));
    if (findFlight(f.number) || any_of(reservations.begin(), reservations.end(), [&](const Reservation& r){return r.flight == f.number;})) {
        cout << "Flight number already used.\n"; return;
    }
    f.from = required("Departure city: "); f.to = required("Arrival city: ");
    if (upper(f.from) == upper(f.to)) { cout << "Cities must differ.\n"; return; }
    f.departure = required("Departure label (e.g. Daily 10:30): ");
    f.seats = number("Total seats (1-99): ", 1, 99);
    f.price = number("Economy fare (PKR): ", 1, 10000000);
    auto next = flights; next.push_back(f); save(FLIGHTS, next); flights = move(next);
    cout << "Flight added.\n";
}
void deleteFlight() {
    string code = upper(required("Flight number: "));
    if (!findFlight(code)) { cout << "Flight not found.\n"; return; }
    for (const auto& r : reservations) if (r.active && r.flight == code) {
        cout << "Cannot delete a flight with active bookings.\n"; return;
    }
    if (upper(input("Delete flight? (Y/N): ")) != "Y") return;
    auto next = flights;
    next.erase(remove_if(next.begin(), next.end(), [&](const Flight& f){return f.number == code;}), next.end());
    save(FLIGHTS, next); flights = move(next); cout << "Flight deleted.\n";
}
void updateFare() {
    Flight* f = findFlight(required("Flight number: "));
    if (!f) { cout << "Flight not found.\n"; return; }
    long long old = f->price;
    f->price = number("New economy fare (PKR): ", 1, 10000000);
    try { save(FLIGHTS, flights); } catch (...) { f->price = old; throw; }
    cout << "Fare updated for future bookings only.\n";
}
void statistics() {
    long long revenue = 0; int active = 0;
    for (const auto& r : reservations) if (r.active) { revenue += r.fare; ++active; }
    heading("ADMIN STATISTICS");
    cout << "Flights: " << flights.size() << "\nPassenger records: " << passengers.size()
         << "\nActive reservations: " << active << "\nCancelled reservations: " << reservations.size()-active
         << "\nSimulated active-ticket revenue: PKR " << revenue << '\n';
}
void adminPanel() {
    heading("ADMIN LOGIN");
    if (!Admin::login()) { cout << "Invalid credentials.\n"; return; }
    while (true) {
        heading("ADMIN PANEL");
        cout << "1. View flights\n2. Add flight\n3. Delete flight\n4. Update fare\n"
             << "5. View all reservations\n6. Statistics\n0. Back\n";
        switch (number("Choice: ",0,6)) {
            case 1: displayFlights(); break;
            case 2: addFlight(); break;
            case 3: deleteFlight(); break;
            case 4: updateFare(); break;
            case 5: if (reservations.empty()) cout << "No reservations.\n"; else for (const auto& r : reservations) printTicket(r); break;
            case 6: statistics(); break;
            case 0: return;
        }
    }
}
int main() {
    try {
        flights = load<Flight>(FLIGHTS);
        passengers = load<Passenger>(PASSENGERS);
        reservations = load<Reservation>(RESERVATIONS);
        while (true) {
            heading("SKYLINE AIRLINES | RESERVATION SYSTEM");
            cout << "1. Display flights\n2. Search flights\n3. Book ticket\n4. Cancel ticket\n"
                 << "5. View reservation\n6. Admin panel\n0. Exit\n";
            switch (number("Choice: ",0,6)) {
                case 1: displayFlights(); break;
                case 2: searchFlight(); break;
                case 3: bookTicket(); break;
                case 4: cancelTicket(); break;
                case 5: viewReservation(); break;
                case 6: adminPanel(); break;
                case 0: cout << "Thank you for using Skyline Airlines.\n"; return 0;
            }
        }
    } catch (const exception& e) {
        if (cin.eof()) { cout << "\nSession ended.\n"; return 0; }
        cerr << "Error: " << e.what() << '\n'; return 1;
    }
}
