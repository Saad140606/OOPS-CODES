#include <iostream>
#include <string>
using namespace std;

class Laptop {
private:
    string brand, model;
    float price;
    int ram;
    static int totalLaptops;
    static float totalPrice;

public:
    // Parameterized Constructor
    Laptop(string b, string m, float p, int r) {
        brand = b; model = m; price = p; ram = r;
        totalLaptops++;
        totalPrice += price;
    }

    // Copy Constructor
    Laptop(const Laptop& l) {
        brand = l.brand; model = l.model;
        price = l.price; ram = l.ram;
        totalLaptops++;
        totalPrice += price;
    }

    void display() const {
        cout << brand << " " << model
             << ", Price: " << price
             << ", RAM: " << ram << "GB" << endl;
    }

    static int getTotalLaptops()  { return totalLaptops; }
    static float getTotalPrice()  { return totalPrice; }
};

int   Laptop::totalLaptops = 0;
float Laptop::totalPrice   = 0;

int main() {
    Laptop l1("Dell", "Inspiron", 60000, 8);
    Laptop l2("HP",   "Pavilion", 70000, 16);
    Laptop l3(l1);  // Copy constructor

    cout << "Laptop 1: "; l1.display();
    cout << "Laptop 2: "; l2.display();
    cout << "Laptop 3 (Copy of Laptop 1): "; l3.display();

    cout << "\nTotal number of laptops: " << Laptop::getTotalLaptops() << endl;
    cout << "Total price of all laptops: " << Laptop::getTotalPrice()  << endl;

    return 0;
}