#ifndef PASSENGER_H
#define PASSENGER_H
#include <string>
#include <iostream>
#include <iomanip>
#include "Flight.h"
struct Passenger {
    int id = 0;
    std::string name;
    int age = 0;
};
inline std::ostream& operator<<(std::ostream& out, const Passenger& p) {
    return out << p.id << ' ' << airline::quoted(p.name) << ' ' << p.age;
}
inline std::istream& operator>>(std::istream& in, Passenger& p) {
    return in >> p.id >> airline::quoted(p.name) >> p.age;
}
#endif
