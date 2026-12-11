# Skyline Airlines — Airline Reservation System

A terminal-only C++11 educational project. All flights, fares and payments are fictional. No database, GUI, API, or third-party library is needed.

## Run in VS Code / Windows

1. Extract the ZIP and open the `Airline-Reservation-System` folder in VS Code.
2. Install a C++11-capable compiler (e.g. modern MinGW-w64 g++) if needed. Open the VS Code terminal in the project folder.
3. Compile and run in PowerShell:

```powershell
g++ -std=c++11 -Wall -Wextra main.cpp -o airline.exe
.\airline.exe
```

Linux/macOS (with a suitable C++ compiler):

```sh
g++ -std=c++11 -Wall -Wextra main.cpp -o airline
./airline
```

Always run from the project folder: the program reads the three text files relative to the working directory. Compile only `main.cpp`; header files are included automatically.

## Features

- List and search demo flights by city.
- Book an available numbered seat, choose a fare class, confirm a simulated payment and print an e-ticket.
- Retrieve a booking using its ID; cancel it to release the seat.
- Persist flights, passengers and reservations between launches.
- Admin: add/delete flights, change future fares, list tickets and view revenue statistics.

## Demo admin credentials

Username: `admin`  
Password: `admin123`

The password is visible when typed, and the credentials are hard-coded for demonstration. This is not a secure real-world reservation system. Booking IDs alone permit lookup and cancellation; use fictional passenger data only.

## Project files

| File | Purpose |
|---|---|
| main.cpp | Menu, input validation, booking logic and storage |
| Flight.h | Flight record and serialization |
| Passenger.h | Passenger record and serialization |
| Reservation.h | Ticket record and serialization |
| Admin.h | Demo admin login |
| flights.txt | Five initial fictional flights |
| passengers.txt | Initially empty passenger records |
| reservations.txt | Initially empty reservation records |
| README.md | Build and usage instructions |

## Notes and limitations

- Fares are in whole Pakistani rupees (PKR); business class costs twice the economy fare. Both fare classes share the same seat inventory in this simplified simulation.
- The departure label is informational, not a date-based scheduling engine. Each flight number has one seat inventory; no recurring real-world flights are modeled.
- No actual payments or refunds are processed. Revenue is the sum of active ticket fares.
- Cancelled records remain in the file; their seats become available again. Existing tickets retain their original fare.
- Text files store quoted strings, one record per line. Do not edit them while the application is running. This is intended for a single running instance, not concurrent bookings or crash-proof multi-file transactions.
- To reset bookings, close the app and empty both `passengers.txt` and `reservations.txt`. Restore `flights.txt` from the ZIP if you want the original demo flights.

Compatibility edition: uses C++11-compatible quoted-field serialization and standard file rename on Unix, or the built-in Windows file replacement API on Windows. No external libraries are required.
