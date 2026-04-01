#include <iostream>
#include <string>
using namespace std;

// ─── Base Class ───────────────────────────────────────────────

class Vehicle {
protected:
    string vehicleID, brand;
    float capacity;
public:
    Vehicle() : vehicleID(""), brand(""), capacity(0) {}
    Vehicle(string id, string b, float c)
        : vehicleID(id), brand(b), capacity(c) {}

    virtual void display() {
        cout << "Vehicle: " << vehicleID
             << "\nBrand: " << brand
             << ", Capacity: " << capacity << "kg\n";
    }
    string getID() { return vehicleID; }
};

// ─── Single Inheritance ───────────────────────────────────────

class Truck : public Vehicle {
protected:
    float loadCapacity;
public:
    Truck() : Vehicle(), loadCapacity(0) {}
    Truck(string id, string b, float c, float lc)
        : Vehicle(id, b, c), loadCapacity(lc) {}

    void display() override {
        cout << "\nVehicle: Truck (" << vehicleID << ")"
             << "\nBrand: " << brand
             << ", Capacity: " << capacity << "kg"
             << ", Load Capacity: " << loadCapacity << "kg\n";
    }
};

class Van : public Vehicle {
    int passengerCapacity;
public:
    Van() : Vehicle(), passengerCapacity(0) {}
    Van(string id, string b, float c, int pc)
        : Vehicle(id, b, c), passengerCapacity(pc) {}

    void display() override {
        cout << "\nVehicle: Van (" << vehicleID << ")"
             << "\nBrand: " << brand
             << ", Capacity: " << capacity << "kg"
             << ", Passenger Capacity: " << passengerCapacity << "\n";
    }
};

class Bike : public Vehicle {
    float fuelEfficiency;
public:
    Bike() : Vehicle(), fuelEfficiency(0) {}
    Bike(string id, string b, float c, float fe)
        : Vehicle(id, b, c), fuelEfficiency(fe) {}

    void display() override {
        cout << "\nVehicle: Bike (" << vehicleID << ")"
             << "\nBrand: " << brand
             << ", Capacity: " << capacity << "kg"
             << ", Fuel Efficiency: " << fuelEfficiency << " km/l\n";
    }
};

// ─── Multilevel Inheritance ───────────────────────────────────

class RefrigeratedTruck : public Truck {
    int temperature;
public:
    RefrigeratedTruck() : Truck(), temperature(0) {}
    RefrigeratedTruck(string id, string b, float c, float lc, int temp)
        : Truck(id, b, c, lc), temperature(temp) {}

    void display() override {
        cout << "\nVehicle: Refrigerated Truck (" << vehicleID << ")"
             << "\nBrand: " << brand
             << ", Capacity: " << capacity << "kg"
             << ", Load Capacity: " << loadCapacity << "kg"
             << ", Temp: " << temperature << "C\n";
    }
};

// ─── Driver Class ─────────────────────────────────────────────

class Driver {
protected:
    string driverName, licenseType;
public:
    Driver() : driverName(""), licenseType("") {}
    Driver(string n, string lt) : driverName(n), licenseType(lt) {}
    string getName()    { return driverName; }
    string getLicense() { return licenseType; }
};

// ─── Multiple Inheritance: DeliveryAgent ─────────────────────

class DeliveryAgent : public Driver {
    Vehicle* assignedVehicle;
public:
    DeliveryAgent() : Driver(), assignedVehicle(nullptr) {}
    DeliveryAgent(string n, string lt)
        : Driver(n, lt), assignedVehicle(nullptr) {}

    void assignVehicle(Vehicle* v) { assignedVehicle = v; }

    void display() {
        cout << driverName << " (" << licenseType << ") -> ";
        if (assignedVehicle)
            cout << "Vehicle (" << assignedVehicle->getID() << ")\n";
        else
            cout << "No vehicle assigned\n";
    }
};

// ─── Main ─────────────────────────────────────────────────────

int main() {
    Truck            t("T101", "Volvo",    10000, 12000);
    Van              v("V202", "Toyota",    2000, 8);
    Bike             b("B303", "Honda",      150, 45);
    RefrigeratedTruck rt("RT404", "Mercedes", 8000, 9000, -5);

    cout << "Transportation System:";
    t.display();
    v.display();
    b.display();
    rt.display();

    DeliveryAgent agents[4];
    agents[0] = DeliveryAgent("Ali Khan",   "Heavy License");
    agents[1] = DeliveryAgent("Sara Ahmed", "Light License");
    agents[2] = DeliveryAgent("Usman Ali",  "Bike License");
    agents[3] = DeliveryAgent("Ahmed Raza", "Heavy License");

    agents[0].assignVehicle(&t);
    agents[1].assignVehicle(&v);
    agents[2].assignVehicle(&b);
    agents[3].assignVehicle(&rt);

    cout << "\nDelivery Agents:\n";
    for (int i = 0; i < 4; i++)
        agents[i].display();

    cout << "\nTotal Vehicles: 4\n";
    cout << "Total Delivery Agents: 4\n";

    return 0;
}