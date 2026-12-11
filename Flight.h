#ifndef FLIGHT_H
#define FLIGHT_H
#include <string>
#include <iostream>
#include <iomanip>
#include <vector>


// C++11 replacement for std::quoted, preserving the original text-file format.
namespace airline {
struct QuotedOut { const std::string& value; };
struct QuotedIn { std::string& value; };
inline QuotedOut quoted(const std::string& s) { return QuotedOut{s}; }
inline QuotedIn quoted(std::string& s) { return QuotedIn{s}; }
inline std::ostream& operator<<(std::ostream& out, QuotedOut q) {
    out.put('"');
    for (char c : q.value) {
        if (c == '"' || c == '\\') out.put('\\');
        out.put(c);
    }
    return out.put('"');
}
inline std::istream& operator>>(std::istream& in, QuotedIn q) {
    in >> std::ws;
    if (in.peek() != '"') return in >> q.value;
    in.get();
    q.value.clear();
    char c;
    while (in.get(c)) {
        if (c == '"') return in;
        if (c == '\\' && !in.get(c)) break;
        q.value += c;
    }
    in.setstate(std::ios::failbit);
    return in;
}
}

struct Flight {
    std::string number, from, to, departure;
    int seats = 0;
    long long price = 0; // PKR, economy fare
};
inline std::ostream& operator<<(std::ostream& out, const Flight& f) {
    return out << airline::quoted(f.number) << ' ' << airline::quoted(f.from) << ' '
               << airline::quoted(f.to) << ' ' << airline::quoted(f.departure) << ' '
               << f.seats << ' ' << f.price;
}
inline std::istream& operator>>(std::istream& in, Flight& f) {
    return in >> airline::quoted(f.number) >> airline::quoted(f.from) >> airline::quoted(f.to)
              >> airline::quoted(f.departure) >> f.seats >> f.price;
}
#endif
