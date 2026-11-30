#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// 1. Structure to store one transaction
struct Transaction {
    string vehNo, type;
    int lane, slot;
    double amount;
};

class TollPlaza {
    Transaction t[100];          // array of structures
    int n = 0;

    // helper: lane = 0 means all lanes, type = "" means all types
    void show(int lane, string type) {
        double sum = 0; int cnt = 0;
        for (int i = 0; i < n; i++)
            if ((lane == 0 || t[i].lane == lane) && (type == "" || t[i].type == type)) {
                cout << t[i].vehNo << "  " << t[i].type << "  Lane " << t[i].lane
                     << "  Slot " << t[i].slot << "  Rs." << t[i].amount << endl;
                sum += t[i].amount; cnt++;
            }
        cout << "Vehicles: " << cnt << "  Total: Rs." << sum << "\n\n";
    }

public:
    static int totalVehicles;    // 4. static member

    // 2. toll rate by vehicle type
    double rate(string type) {
        if (type == "car")   return 50;
        if (type == "bus")   return 100;
        if (type == "truck") return 150;
        return 30;               // bike
    }

    void add(string vehNo, string type, int lane, int slot, bool returnTrip = false) {
        double amt = rate(type);
        if (returnTrip) amt *= 0.5;          // 50% return-journey discount
        t[n++] = {vehNo, type, lane, slot, amt};
        totalVehicles++;
    }

    // 3. Overloaded report functions
    void report()                       { cout << "--- All Lanes ---\n";      show(0, ""); }
    void report(int lane)               { cout << "--- Lane " << lane << " ---\n"; show(lane, ""); }
    void report(int lane, string type)  { cout << "--- Lane " << lane << " / " << type << " ---\n"; show(lane, type); }

    // 5. Write shift summary to file
    void saveToFile() {
        ofstream f("shift_report.txt");
        double sum = 0;
        for (int i = 0; i < n; i++) {
            f << t[i].vehNo << " " << t[i].type << " Lane" << t[i].lane
              << " Slot" << t[i].slot << " Rs." << t[i].amount << "\n";
            sum += t[i].amount;
        }
        f << "Total Vehicles: " << totalVehicles << "\nTotal Revenue: Rs." << sum << "\n";
        f.close();
    }
};

int TollPlaza::totalVehicles = 0;

int main() {
    TollPlaza p;
    p.add("RJ14AB1234", "car",   1, 1);
    p.add("RJ14CD5678", "bus",   2, 1);
    p.add("RJ20EF9012", "truck", 1, 2);
    p.add("RJ14AB1234", "car",   1, 2, true);   // return journey
    p.add("RJ14GH3456", "bike",  2, 2);

    p.report();            // all lanes
    p.report(1);           // one lane
    p.report(1, "car");    // one lane + one vehicle type

    cout << "Total vehicles passed: " << TollPlaza::totalVehicles << endl;
    p.saveToFile();
    cout << "shift_report.txt created.\n";
    return 0;
}
