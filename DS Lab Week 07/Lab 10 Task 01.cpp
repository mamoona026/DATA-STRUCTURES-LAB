#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

struct Patient {
    string name;
    int conditionSeverity;
    int arrivalID;

    Patient(string n, int sev, int id) : name(n), conditionSeverity(sev), arrivalID(id) {}
};

struct ComparePatient {
    bool operator()(const Patient& p1, const Patient& p2) {
        if (p1.conditionSeverity != p2.conditionSeverity) {
            return p1.conditionSeverity < p2.conditionSeverity; 
        }
        return p1.arrivalID > p2.arrivalID;
    }
};

void displayPatient(Patient p) {
    cout << "Name: " << p.name 
         << " | Severity: " << p.conditionSeverity 
         << " | Arrival ID: " << p.arrivalID << endl;
}

int main() {
    priority_queue<Patient, vector<Patient>, ComparePatient> hospitalQueue;

    int arrivalCounter = 0;

    cout << "--- Hospital Registration System ---" << endl;
    cout << "Adding patients to the queue...\n" << endl;

    hospitalQueue.push(Patient("Alice", 5, ++arrivalCounter));
    hospitalQueue.push(Patient("Bob", 9, ++arrivalCounter));
    hospitalQueue.push(Patient("Charlie", 2, ++arrivalCounter));
    hospitalQueue.push(Patient("David", 10, ++arrivalCounter));
    hospitalQueue.push(Patient("Eve", 9, ++arrivalCounter));

    cout << "Current Queue (Order of Treatment):" << endl;
    
    while (!hospitalQueue.empty()) {
        Patient currentPatient = hospitalQueue.top();
        displayPatient(currentPatient);
        hospitalQueue.pop();
    }

    cout << "\nAll patients have been processed." << endl;

    return 0;
}
