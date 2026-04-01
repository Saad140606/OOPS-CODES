#include <iostream>
#include <string>
using namespace std;

class HeartMonitor {
public:
    int heartRate;
    bool active;
    HeartMonitor() : heartRate(0), active(false) {}
    HeartMonitor(int hr) : heartRate(hr), active(true) {}
};

class BPMonitor {
public:
    int systolic, diastolic;
    bool active;
    BPMonitor() : systolic(0), diastolic(0), active(false) {}
    BPMonitor(int s, int d) : systolic(s), diastolic(d), active(true) {}
};

class OxygenSensor {
public:
    int oxygenLevel;
    bool active;
    OxygenSensor() : oxygenLevel(0), active(false) {}
    OxygenSensor(int o) : oxygenLevel(o), active(true) {}
};

class Patient {
private:
    string name;
    int patientID;

    static const int MAX_HEART   = 2;
    static const int MAX_BP      = 2;
    static const int MAX_OXYGEN  = 3;

    HeartMonitor  heartMonitors[MAX_HEART];
    BPMonitor     bpMonitors[MAX_BP];
    OxygenSensor  oxygenSensors[MAX_OXYGEN];

    int heartCount;
    int bpCount;
    int oxygenCount;

public:
    Patient(string n, int id) : name(n), patientID(id),
        heartCount(0), bpCount(0), oxygenCount(0) {}

    void addHeartMonitor(HeartMonitor hm) {
        if (heartCount < MAX_HEART)
            heartMonitors[heartCount++] = hm;
        else
            cout << "Max heart monitors (2) reached!\n";
    }

    void addBPMonitor(BPMonitor bp) {
        if (bpCount < MAX_BP)
            bpMonitors[bpCount++] = bp;
        else
            cout << "Max BP monitors (2) reached!\n";
    }

    void addOxygenSensor(OxygenSensor os) {
        if (oxygenCount < MAX_OXYGEN)
            oxygenSensors[oxygenCount++] = os;
        else
            cout << "Max oxygen sensors (3) reached!\n";
    }

    float calculateRiskScore() {
        float score = 0;
        for (int i = 0; i < heartCount; i++)
            if (heartMonitors[i].heartRate > 100 ||
                heartMonitors[i].heartRate < 60)
                score += 2;

        for (int i = 0; i < bpCount; i++)
            if (bpMonitors[i].systolic  > 130 ||
                bpMonitors[i].diastolic > 85)
                score += 2;

        for (int i = 0; i < oxygenCount; i++)
            if (oxygenSensors[i].oxygenLevel < 95)
                score += 1.5;

        return score;
    }

    void display() {
        cout << "Patient: " << name
             << ", Patient ID: " << patientID << "\n\n";

        for (int i = 0; i < heartCount; i++)
            cout << "Heart Monitor " << i+1
                 << ": Heart Rate: " << heartMonitors[i].heartRate
                 << " bpm\n";

        cout << endl;

        for (int i = 0; i < bpCount; i++)
            cout << "BP Monitor " << i+1
                 << ": Systolic: "  << bpMonitors[i].systolic
                 << " mmHg, Diastolic: " << bpMonitors[i].diastolic
                 << " mmHg\n";

        cout << endl;

        for (int i = 0; i < oxygenCount; i++)
            cout << "Oxygen Sensor " << i+1
                 << ": Oxygen Level: " << oxygenSensors[i].oxygenLevel
                 << "%\n";

        cout << "\nTotal number of Heart Monitors: "  << heartCount  << endl;
        cout << "Total number of BP Monitors: "       << bpCount     << endl;
        cout << "Total number of Oxygen Sensors: "    << oxygenCount << endl;
        cout << "\nOverall Health Risk Score: "
             << calculateRiskScore() << endl;
    }
};

int main() {
    Patient p("Ali Khan", 101);

    p.addHeartMonitor(HeartMonitor(78));
    p.addHeartMonitor(HeartMonitor(92));
    p.addBPMonitor(BPMonitor(120, 80));
    p.addBPMonitor(BPMonitor(140, 90));
    p.addOxygenSensor(OxygenSensor(98));
    p.addOxygenSensor(OxygenSensor(95));
    p.addOxygenSensor(OxygenSensor(92));

    p.display();
    return 0;
}