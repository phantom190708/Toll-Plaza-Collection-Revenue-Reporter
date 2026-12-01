2#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Transaction {
    string vehNo, type, slot;
    int lane;
    double amount;
};

class TollPlaza {
    Transaction* t;
    int n, cap;

    void resize() {
        cap += 1;
        Transaction* temp = new Transaction[cap];
        for (int i = 0; i < n; i++) temp[i] = t[i];
        delete[] t;
        t = temp;
    }

    double rate(const string& type) {
        if (type == "car")   return 50;
        if (type == "bus")   return 100;
        if (type == "truck") return 150;
        return 30; // bike
    }

    // Digits ke beech automatically ':' lagata hai (e.g. 1210 -> 12:10, 930 -> 09:30)
    string formatTime(const string& raw) {
        string d = "";
        for (char c : raw) {
            if (c >= '0' && c <= '9') d += c;
        }
        if (d.length() == 3) d = "0" + d;
        if (d.length() >= 4) {
            return d.substr(0, 2) + ":" + d.substr(2, 2);
        }
        return raw;
    }

    void show(int lane, const string& type) {
        double sum = 0; int cnt = 0;
        for (int i = 0; i < n; i++) {
            if ((lane == 0 || t[i].lane == lane) && (type == "" || t[i].type == type)) {
                cout << t[i].vehNo << " | " << t[i].type << " | Lane " << t[i].lane
                     << " | " << t[i].slot << " | Rs." << t[i].amount << "\n";
                sum += t[i].amount; cnt++;
            }
        }
        cout << "Vehicles: " << cnt << " | Total: Rs." << sum << "\n\n";
    }

public:
    static int totalVehicles;

    TollPlaza(int initialCap = 0) : n(0), cap(initialCap) {
        t = (cap > 0) ? new Transaction[cap] : nullptr;
    }

    ~TollPlaza() { delete[] t; }

    void addEntry() {
        if (n == cap) resize();

        string vehNo, type, rawTime;
        int lane;
        char ret;

        cout << "Vehicle No: "; cin >> vehNo;
        cout << "Vehicle Type (car/bus/truck/bike): "; cin >> type;

        do {
            cout << "Lane (1-5): "; cin >> lane;
        } while (lane < 1 || lane > 5);

        cout << "Time (e.g. 1210 or 0930): "; cin >> rawTime;
        string slot = formatTime(rawTime);

        cout << "Return trip? (y/n): "; cin >> ret;

        double amt = rate(type);
        if (ret == 'y' || ret == 'Y') amt *= 0.5;

        t[n++] = {vehNo, type, slot, lane, amt};
        totalVehicles++;
        cout << "Added! Time: " << slot << " | Toll Charged: Rs." << amt << "\n\n";
    }

    void report()                      { cout << "=== All Lanes ===\n";         show(0, ""); }
    void report(int lane)              { cout << "=== Lane " << lane << " ===\n"; show(lane, ""); }
    void report(int lane, string type) { cout << "=== Lane " << lane << " / " << type << " ===\n"; show(lane, type); }

    void saveToFile() {
        ofstream f("shift_report.txt");
        double sum = 0;
        for (int i = 0; i < n; i++) {
            f << t[i].vehNo << " | " << t[i].type << " | Lane " << t[i].lane
              << " | " << t[i].slot << " | Rs." << t[i].amount << "\n";
            sum += t[i].amount;
        }
        f << "Total Vehicles: " << totalVehicles << "\nTotal Revenue: Rs." << sum << "\n";
        f.close();
        cout << "Saved to shift_report.txt\n";
    }
};

int TollPlaza::totalVehicles = 0;

int main() {
    TollPlaza plaza;
    int ch;

    while (true) {
        cout << "1.Add Vehicle  2.All Report  3.Lane Report  4.Lane+Type Report  5.Save shift_report.txt  6.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            plaza.addEntry();
        } else if (ch == 2) {
            plaza.report();
        } else if (ch == 3) {
            int l; cout << "Lane (1-5): "; cin >> l; plaza.report(l);
        } else if (ch == 4) {
            int l; string tp; cout << "Lane (1-5) & Type: "; cin >> l >> tp; plaza.report(l, tp);
        } else if (ch == 5) {
            plaza.saveToFile();
        } else if (ch == 6) {
            char saveEnd;
            cout << "Save shift_report.txt before exit? (y/n): "; cin >> saveEnd;
            if (saveEnd == 'y' || saveEnd == 'Y') plaza.saveToFile();
            break;
        }
    }
    return 0;
}