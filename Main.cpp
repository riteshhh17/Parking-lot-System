#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

enum class Size { Small = 0, Medium = 1, Large = 2 };

//Types of vechicles
class Vehicle {
    string plate_;                                   
public:
    explicit Vehicle(string plate) : plate_(move(plate)) {}
    virtual ~Vehicle() = default;                    
    const string& plate() const { return plate_; }
    virtual Size   size() const = 0;                
    virtual double ratePerHour() const = 0;
    virtual string type() const = 0;
};

class Bike : public Vehicle {
public:
    using Vehicle::Vehicle;
    Size   size() const override { return Size::Small; }
    double ratePerHour() const override { return 10; }
    string type() const override { return "Bike"; }
};
class Car : public Vehicle {
public:
    using Vehicle::Vehicle;
    Size   size() const override { return Size::Medium; }
    double ratePerHour() const override { return 20; }
    string type() const override { return "Car"; }
};
class Truck : public Vehicle {
public:
    using Vehicle::Vehicle;
    Size   size() const override { return Size::Large; }
    double ratePerHour() const override { return 40; }
    string type() const override { return "Truck"; }
};

//Parking lot implementation
struct Slot   { int id; Size size; bool free; };
struct Ticket { int id; string plate; int slotId; double rate; };

class ParkingLot {
    vector<Slot> slots_;                             
    unordered_map<int, Ticket> active_;              
    unordered_set<string> parked_;                   
    int nextTicket_ = 1;

public:
    ParkingLot(int small, int medium, int large) {
        int id = 1;
        for (int i = 0; i < small;  ++i) slots_.push_back({id++, Size::Small,  true});
        for (int i = 0; i < medium; ++i) slots_.push_back({id++, Size::Medium, true});
        for (int i = 0; i < large;  ++i) slots_.push_back({id++, Size::Large,  true});
    }

    //Parks a vehicle and returns a ticket id. Throws if no free slot or duplicate plate.
    int park(const Vehicle& v) {
        if (parked_.count(v.plate())) throw runtime_error("already parked: " + v.plate());
        for (Slot& s : slots_) {
            if (s.free && s.size >= v.size()) {
                s.free = false;
                parked_.insert(v.plate());
                int tid = nextTicket_++;
                active_[tid] = Ticket{tid, v.plate(), s.id, v.ratePerHour()};
                return tid;
            }
        }
        throw runtime_error("no free slot for " + v.type());
    }

    // Returns the fee. Any started hour is charged, minimum 1 hour.
    double unpark(int ticketId, int hours) {
        auto it = active_.find(ticketId);
        if (it == active_.end()) throw runtime_error("invalid ticket");
        if (hours < 1) hours = 1;
        const Ticket t = it->second;
        slots_[t.slotId - 1].free = true;            
        parked_.erase(t.plate);
        active_.erase(it);
        return hours * t.rate;
    }

    int freeSlots() const {
        int n = 0;
        for (const Slot& s : slots_) n += s.free;
        return n;
    }
};

int main() {
    ParkingLot lot(1, 2, 1);                         

    vector<unique_ptr<Vehicle>> vehicles;            
    vehicles.push_back(make_unique<Bike>("B-1"));
    vehicles.push_back(make_unique<Car>("C-1"));
    vehicles.push_back(make_unique<Truck>("T-1"));

    vector<int> tickets;
    for (auto& v : vehicles) {
        int t = lot.park(*v);
        tickets.push_back(t);
        cout << v->type() << " " << v->plate() << " parked, ticket " << t
             << ", free slots: " << lot.freeSlots() << "\n";
    }

    cout << "Car leaves after 3h, fee = " << lot.unpark(tickets[1], 3) << "\n";
    cout << "Truck leaves after 2h, fee = " << lot.unpark(tickets[2], 2) << "\n";

    // Testing
    assert(lot.freeSlots() == 3);  
    try { Bike dup("B-1"); lot.park(dup); assert(false); }
    catch (const runtime_error&) {}                 
    try { lot.unpark(999, 1); assert(false); }
    catch (const runtime_error&) {}                  

    ParkingLot tiny(0, 0, 1);
    tiny.park(Truck("T-9"));
    try { tiny.park(Bike("B-9")); assert(false); }
    catch (const runtime_error& e) { cout << "Full: " << e.what() << "\n"; }

    cout << "all checks passed\n";
}
