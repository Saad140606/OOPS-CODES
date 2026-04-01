#include <iostream>
#include <string>
using namespace std;

// ─── Device Classes ───────────────────────────────────────────

class Light {
public:
    int brightness;
    float power;
    bool active;
    Light() : brightness(0), power(0), active(false) {}
    Light(int b, float p) : brightness(b), power(p), active(true) {}
};

class AirConditioner {
public:
    float tonnage;
    float power;
    bool active;
    AirConditioner() : tonnage(0), power(0), active(false) {}
    AirConditioner(float t, float p) : tonnage(t), power(p), active(true) {}
};

class SecurityCamera {
public:
    string resolution;
    float power;
    bool active;
    SecurityCamera() : resolution(""), power(0), active(false) {}
    SecurityCamera(string r, float p) : resolution(r), power(p), active(true) {}
};

// ─── House Class ──────────────────────────────────────────────

class House {
private:
    string name;
    string controllerID;

    static const int MAX_LIGHTS  = 3;
    static const int MAX_ACS     = 5;
    static const int MAX_CAMERAS = 4;

    Light           lights[MAX_LIGHTS];
    AirConditioner  acs[MAX_ACS];
    SecurityCamera  cameras[MAX_CAMERAS];

    int lightCount;
    int acCount;
    int cameraCount;

public:
    House(string n, string id) : name(n), controllerID(id),
        lightCount(0), acCount(0), cameraCount(0) {}

    void addLight(Light l) {
        if (lightCount < MAX_LIGHTS)
            lights[lightCount++] = l;
        else
            cout << "Max lights (3) reached!\n";
    }

    void addAC(AirConditioner ac) {
        if (acCount < MAX_ACS)
            acs[acCount++] = ac;
        else
            cout << "Max ACs (5) reached!\n";
    }

    void addCamera(SecurityCamera cam) {
        if (cameraCount < MAX_CAMERAS)
            cameras[cameraCount++] = cam;
        else
            cout << "Max cameras (4) reached!\n";
    }

    float calculateTotalPower() {
        float total = 0;
        for (int i = 0; i < lightCount;  i++) total += lights[i].power;
        for (int i = 0; i < acCount;     i++) total += acs[i].power;
        for (int i = 0; i < cameraCount; i++) total += cameras[i].power;
        return total;
    }

    void display() {
        cout << "House: " << name << endl;
        cout << "Controller ID: " << controllerID << "\n\n";

        cout << "Lights:\n";
        for (int i = 0; i < lightCount; i++)
            cout << "  Light " << i+1
                 << " -> Brightness: " << lights[i].brightness
                 << " lumens, Power: "  << lights[i].power << "W\n";

        cout << "\nAir Conditioners:\n";
        for (int i = 0; i < acCount; i++)
            cout << "  AC " << i+1
                 << " -> Tonnage: " << acs[i].tonnage
                 << " Ton, Power: "  << acs[i].power << "W\n";

        cout << "\nSecurity Cameras:\n";
        for (int i = 0; i < cameraCount; i++)
            cout << "  Camera " << i+1
                 << " -> Resolution: " << cameras[i].resolution
                 << ", Power: "         << cameras[i].power << "W\n";

        cout << "\nTotal Lights: "  << lightCount  << endl;
        cout << "Total ACs: "       << acCount     << endl;
        cout << "Total Cameras: "   << cameraCount << endl;
        cout << "\nTotal Power Consumption: "
             << calculateTotalPower() << "W\n";
    }
};

// ─── Main ──────────────────────────────────────────────────────

int main() {
    House h("Smart Villa", "CTRL-101");

    h.addLight(Light(800, 15));
    h.addLight(Light(600, 8));

    h.addAC(AirConditioner(1.5, 1500));
    h.addAC(AirConditioner(2.0, 2000));

    h.addCamera(SecurityCamera("1080p", 5));
    h.addCamera(SecurityCamera("4K",    10));

    h.display();

    return 0;
}