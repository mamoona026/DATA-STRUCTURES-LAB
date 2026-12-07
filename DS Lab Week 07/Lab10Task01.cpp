#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

// Structure to store patient information
struct Patient {
    int id;
    string name;
    int age;
    string condition;
    int priority;
    int arrival;
};

// Comparator function to sort patients by priority
bool comparePatients(Patient a, Patient b) {
    if (a.priority == b.priority)
        return a.arrival < b.arrival;

    return a.priority > b.priority;
}

// Hospital class using Priority Queue (Max Heap)
class Hospital {
private:
    vector<Patient> patients;
    int nextId;
    int arrivalCount;

    // Check which patient has higher priority
    bool higherPriority(Patient a, Patient b) {
        if (a.priority == b.priority)
            return a.arrival < b.arrival;

        return a.priority > b.priority;
    }

    // Move patient upward after insertion
    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (higherPriority(patients[index], patients[parent])) {
                swap(patients[index], patients[parent]);
                index = parent;
            }
            else {
                break;
            }
        }
    }

    // Move patient downward after deletion
    void heapifyDown(int index) {
        int size = patients.size();

        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int highest = index;

            if (left < size &&
                higherPriority(patients[left], patients[highest])) {
                highest = left;
            }

            if (right < size &&
                higherPriority(patients[right], patients[highest])) {
                highest = right;
            }

            if (highest != index) {
                swap(patients[index], patients[highest]);
                index = highest;
            }
            else {
                break;
            }
        }
    }

public:

    // Constructor
    Hospital() {
        nextId = 1;
        arrivalCount = 0;
    }

    // Register a new patient
    void registerPatient() {
        Patient p;

        p.id = nextId++;

        cout << "\nEnter Patient Name: ";
        cin >> ws;
        getline(cin, p.name);

        cout << "Enter Patient Age: ";
        cin >> p.age;

        cout << "\nSelect Medical Condition:\n";
        cout << "1. Critical\n";
        cout << "2. Emergency\n";
        cout << "3. Serious\n";
        cout << "4. Moderate\n";
        cout << "5. Normal\n";

        int choice;
        cout << "Enter your choice: ";
        cin >> choice;

        // Assign priority according to condition
        switch (choice) {
            case 1:
                p.condition = "Critical";
                p.priority = 5;
                break;

            case 2:
                p.condition = "Emergency";
                p.priority = 4;
                break;

            case 3:
                p.condition = "Serious";
                p.priority = 3;
                break;

            case 4:
                p.condition = "Moderate";
                p.priority = 2;
                break;

            case 5:
                p.condition = "Normal";
                p.priority = 1;
                break;

            default:
                cout << "Invalid condition!\n";
                nextId--;
                return;
        }

        p.arrival = arrivalCount++;

        // Insert patient into Max Heap
        patients.push_back(p);
        heapifyUp(patients.size() - 1);

        cout << "\nPatient registered successfully!\n";
    }

    // Treat patient with highest priority
    void treatPatient() {
        if (patients.empty()) {
            cout << "\nNo patients available!\n";
            return;
        }

        // Root contains the highest priority patient
        Patient p = patients[0];

        cout << "\nPatient Being Treated:\n";
        cout << "Patient ID: " << p.id << endl;
        cout << "Name: " << p.name << endl;
        cout << "Age: " << p.age << endl;
        cout << "Condition: " << p.condition << endl;
        cout << "Priority: " << p.priority << endl;

        // Delete root and restore Max Heap
        patients[0] = patients.back();
        patients.pop_back();

        if (!patients.empty()) {
            heapifyDown(0);
        }

        cout << "\nPatient removed from waiting queue.\n";
    }

    // Display all waiting patients in priority order
    void displayPatients() {
        if (patients.empty()) {
            cout << "\nNo patients in waiting queue!\n";
            return;
        }

        // Sort a copy without changing original heap
        vector<Patient> temp = patients;

        sort(temp.begin(), temp.end(), comparePatients);

        cout << "\n===== HOSPITAL PATIENT QUEUE =====\n";

        // C++98 compatible loop
        for (int i = 0; i < temp.size(); i++) {
            Patient p = temp[i];

            cout << "\nPatient ID: " << p.id;
            cout << "\nName: " << p.name;
            cout << "\nAge: " << p.age;
            cout << "\nCondition: " << p.condition;
            cout << "\nPriority: " << p.priority;
            cout << "\n-------------------------\n";
        }
    }
};

// Main Function
int main() {
    Hospital h;
    int choice;

    do {
        cout << "\n===== HOSPITAL REGISTRATION SYSTEM =====\n";
        cout << "1. Register New Patient\n";
        cout << "2. Treat Highest Priority Patient\n";
        cout << "3. Display Waiting Patients\n";
        cout << "4. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                h.registerPatient();
                break;

            case 2:
                h.treatPatient();
                break;

            case 3:
                h.displayPatients();
                break;

            case 4:
                cout << "\nExiting Hospital System...\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 4);

    return 0;
}
