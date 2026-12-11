#ifndef RESERVATION_H
#define RESERVATION_H
#include <string>
#include <iostream>
#include <iomanip>
#include "Flight.h"
struct Reservation {
    int id = 0, passengerId = 0, seat = 0;
    std::string flight, from, to, departure, travelClass;
    long long fare = 0;
    bool active = true;
};
inline std::ostream& operator<<(std::ostream& out, const Reservation& r) {
    return out << r.id << ' ' << r.passengerId << ' ' << airline::quoted(r.flight) << ' '
               << airline::quoted(r.from) << ' ' << airline::quoted(r.to) << ' '
               << airline::quoted(r.departure) << ' ' << r.seat << ' '
               << airline::quoted(r.travelClass) << ' ' << r.fare << ' ' << r.active;
}
inline std::istream& operator>>(std::istream& in, Reservation& r) {
    return in >> r.id >> r.passengerId >> airline::quoted(r.flight) >> airline::quoted(r.from)
              >> airline::quoted(r.to) >> airline::quoted(r.departure) >> r.seat
              >> airline::quoted(r.travelClass) >> r.fare >> r.active;
}
#endif
