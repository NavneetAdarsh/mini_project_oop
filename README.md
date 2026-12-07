# ✈️ Airline Ticket Reservation System (C++ OOP Mini Project)

A lightweight, object-oriented Airline Ticket Reservation System developed in C++ that simulates flight scheduling, dynamic fare calculation, ticket booking/cancellation, and persistent receipt generation.

## 🚀 Key Features
- **Flight Schedule & Seat Tracking:** Displays domestic and international flights with real-time seat availability.
- **Dynamic Fare Calculation:** Computes ticket pricing based on flight category (`Domestic` vs. `International`) and cabin class (`Economy` vs. `Business`).
- **Booking & Cancellation:** Generates unique PNR numbers upon booking and restores seat counts on cancellation.
- **Error Handling:** Uses `try-catch-throw` blocks to handle full flights or invalid flight numbers.
- **File Persistence:** Automatically logs confirmed e-tickets to `tickets.txt`.

## 🧠 OOP Concepts Demonstrated
- **Abstraction & Encapsulation:** Abstract `Flight` base class with pure virtual functions and protected attributes.
- **Inheritance:** `DomesticFlight` and `InternationalFlight` subclasses extending `Flight`.
- **Runtime Polymorphism:** Dynamic method dispatch via `vector<Flight*>` base pointers.
- **Dynamic Memory Management:** Heap allocation and cleanup using `new` and `delete`.

## 🛠️ How to Compile & Run
```bash
g++ main.cpp -o airline_system
./airline_system
```

## 👨‍💻 Author
- **Navneet Adarsh** (Roll No: `2508580100031`)

