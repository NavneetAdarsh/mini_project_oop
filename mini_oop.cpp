#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <stdexcept>
using namespace std;

// Abstract Base Class
class Flight {
protected:
    string flightNo, route;
    double baseFare;
    int availableSeats;

public:
    Flight(string fn, string r, double fare, int seats)
        : flightNo(fn), route(r), baseFare(fare), availableSeats(seats) {}

    string getFlightNo() const { return flightNo; }
    string getRoute() const { return route; }
    int getSeats() const { return availableSeats; }

    void bookSeat() {
        if (availableSeats <= 0)
            throw runtime_error("No seats available on flight " + flightNo);
        availableSeats--;
    }

    void cancelSeat() { availableSeats++; }

    virtual double calculateFare(string seatClass) const = 0;
    virtual void display() const = 0;
    virtual ~Flight() {}
};

// Derived Class 1: Domestic Flight
class DomesticFlight : public Flight {
public:
    DomesticFlight(string fn, string r, double fare, int seats)
        : Flight(fn, r, fare, seats) {}

    double calculateFare(string seatClass) const override {
        double multiplier = (seatClass == "Business") ? 1.8 : 1.0;
        return (baseFare * multiplier) + 500.0; // Rs.500 domestic tax
    }

    void display() const override {
        cout << "[Domestic]      " << flightNo << " | " << route
             << " | Base: Rs." << baseFare << " | Seats: " << availableSeats << endl;
    }
};

// Derived Class 2: International Flight
class InternationalFlight : public Flight {
public:
    InternationalFlight(string fn, string r, double fare, int seats)
        : Flight(fn, r, fare, seats) {}

    double calculateFare(string seatClass) const override {
        double multiplier = (seatClass == "Business") ? 2.2 : 1.0;
        return (baseFare * multiplier) + 3500.0; // Rs.3500 international tax
    }

    void display() const override {
        cout << "[International] " << flightNo << " | " << route
             << " | Base: Rs." << baseFare << " | Seats: " << availableSeats << endl;
    }
};

// Controller Class
class ReservationSystem {
private:
    vector<Flight*> flights;
    int pnrCounter = 1001;

    void saveReceiptToFile(int pnr, string name, long long id, string fn,
                           string route, string seatClass, double total) {
        ofstream fout("tickets.txt", ios::app);
        fout << "PNR: " << pnr << " | Passenger: " << name << " (" << id << ")"
             << " | Flight: " << fn << " (" << route << ") | Class: " << seatClass
             << " | Fare: Rs." << total << "\n";
        fout.close();
    }

public:
    void addFlight(Flight* f) { flights.push_back(f); }

    void showSchedule() const {
        cout << "\n=== Flight Schedule ===" << endl;
        for (const auto* f : flights) f->display();
    }

    void bookTicket(string fn, string passenger, long long id, string seatClass) {
        try {
            for (auto* f : flights) {
                if (f->getFlightNo() == fn) {
                    f->bookSeat();
                    double total = f->calculateFare(seatClass);
                    int pnr = pnrCounter++;

                    cout << "\n--- Confirmed E-Ticket ---" << endl;
                    cout << "PNR Number  : PNR" << pnr << endl;
                    cout << "Passenger   : " << passenger << " (" << id << ")" << endl;
                    cout << "Flight      : " << fn << " (" << f->getRoute() << ")" << endl;
                    cout << "Seat Class  : " << seatClass << endl;
                    cout << "Total Fare  : Rs." << total << endl;

                    saveReceiptToFile(pnr, passenger, id, fn, f->getRoute(), seatClass, total);
                    return;
                }
            }
            throw invalid_argument("Invalid Flight Number: " + fn);
        }
        catch (const exception& e) {
            cout << "\n[Booking Error] " << e.what() << endl;
        }
    }

    void cancelTicket(string fn) {
        for (auto* f : flights) {
            if (f->getFlightNo() == fn) {
                f->cancelSeat();
                cout << "\n[Cancelled] 1 seat restored on flight " << fn << "." << endl;
                return;
            }
        }
    }

    ~ReservationSystem() {
        for (auto* f : flights) delete f;
    }
};

int main() {
    ReservationSystem airline;
    airline.addFlight(new DomesticFlight("AI-202", "Lucknow -> Delhi", 4500, 2));
    airline.addFlight(new InternationalFlight("AI-905", "Delhi -> Dubai", 18000, 1));

    airline.showSchedule();

    // Valid Bookings
    airline.bookTicket("AI-202", "Navneet Adarsh", 2508580100031, "Business");
    airline.bookTicket("AI-905", "Navneet Adarsh", 2508580100031, "Economy");

    // Testing Exception Handling (Flight AI-905 is now full)
    airline.bookTicket("AI-905", "Rohan Verma", 2508580100032, "Economy");

    // Testing Cancellation & Updated Schedule
    airline.cancelTicket("AI-905");
    airline.showSchedule();

    return 0;
}
