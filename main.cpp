#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

const string FILE_NAME = "visitors.txt";

struct Visitor {
    int passId;
    string visitorName;
    string patientName;
    string relation;
    string visitDate;
    string entryTime;
};

string currentDateTime() {
    time_t now = time(nullptr);
    tm *local = localtime(&now);
    stringstream output;
    output << put_time(local, "%d-%m-%Y %I:%M:%S %p");
    return output.str();
}

vector<Visitor> loadVisitors() {
    vector<Visitor> visitors;
    ifstream file(FILE_NAME);
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        Visitor v;
        string id;

        if (getline(ss, id, '|') &&
            getline(ss, v.visitorName, '|') &&
            getline(ss, v.patientName, '|') &&
            getline(ss, v.relation, '|') &&
            getline(ss, v.visitDate, '|') &&
            getline(ss, v.entryTime, '|')) {
            try {
                v.passId = stoi(id);
                visitors.push_back(v);
            } catch (...) {
                // Skip an invalid record.
            }
        }
    }
    return visitors;
}

void saveVisitor(const Visitor &v) {
    ofstream file(FILE_NAME, ios::app);
    file << v.passId << '|'
         << v.visitorName << '|'
         << v.patientName << '|'
         << v.relation << '|'
         << v.visitDate << '|'
         << v.entryTime << '\n';
}

void addVisitor() {
    vector<Visitor> visitors = loadVisitors();
    Visitor v;
    v.passId = 1001;

    for (const Visitor &existing : visitors) {
        if (existing.passId >= v.passId) {
            v.passId = existing.passId + 1;
        }
    }

    cout << "\n--- Add New Visitor ---\n";
    cout << "Visitor name: ";
    getline(cin, v.visitorName);
    cout << "Patient name: ";
    getline(cin, v.patientName);
    cout << "Relation with patient: ";
    getline(cin, v.relation);
    cout << "Visit date (DD-MM-YYYY): ";
    getline(cin, v.visitDate);

    if (v.visitorName.empty() || v.patientName.empty() ||
        v.relation.empty() || v.visitDate.empty()) {
        cout << "\nAll fields are required. Visitor was not saved.\n";
        return;
    }

    // The | character is used as the file separator.
    if (v.visitorName.find('|') != string::npos ||
        v.patientName.find('|') != string::npos ||
        v.relation.find('|') != string::npos ||
        v.visitDate.find('|') != string::npos) {
        cout << "\nPlease do not use the | character in any field.\n";
        return;
    }

    v.entryTime = currentDateTime();
    saveVisitor(v);

    cout << "\nVisitor pass generated successfully!\n";
    cout << "------------------------------------\n";
    cout << "       HOSPITAL VISITOR PASS\n";
    cout << "------------------------------------\n";
    cout << "Pass ID       : " << v.passId << '\n';
    cout << "Visitor Name  : " << v.visitorName << '\n';
    cout << "Patient Name  : " << v.patientName << '\n';
    cout << "Relation      : " << v.relation << '\n';
    cout << "Visit Date    : " << v.visitDate << '\n';
    cout << "Entry Time    : " << v.entryTime << '\n';
    cout << "------------------------------------\n";
}

void viewVisitors() {
    vector<Visitor> visitors = loadVisitors();

    cout << "\n--- All Visitor Records ---\n";
    if (visitors.empty()) {
        cout << "No visitor records found.\n";
        return;
    }

    for (const Visitor &v : visitors) {
        cout << "\nPass ID      : " << v.passId
             << "\nVisitor Name : " << v.visitorName
             << "\nPatient Name : " << v.patientName
             << "\nRelation     : " << v.relation
             << "\nVisit Date   : " << v.visitDate
             << "\nEntry Time   : " << v.entryTime << '\n';
        cout << "------------------------------------\n";
    }
}

void searchVisitor() {
    int id;
    cout << "\nEnter Pass ID to search: ";
    if (!(cin >> id)) {
        cout << "Invalid ID.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Visitor> visitors = loadVisitors();
    for (const Visitor &v : visitors) {
        if (v.passId == id) {
            cout << "\nVisitor found:\n";
            cout << "Pass ID      : " << v.passId
                 << "\nVisitor Name : " << v.visitorName
                 << "\nPatient Name : " << v.patientName
                 << "\nRelation     : " << v.relation
                 << "\nVisit Date   : " << v.visitDate
                 << "\nEntry Time   : " << v.entryTime << '\n';
            return;
        }
    }
    cout << "No visitor found with Pass ID " << id << ".\n";
}

void deleteVisitor() {
    int id;
    cout << "\nEnter Pass ID to delete: ";
    if (!(cin >> id)) {
        cout << "Invalid ID.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Visitor> visitors = loadVisitors();
    ofstream file(FILE_NAME, ios::trunc);
    bool found = false;

    for (const Visitor &v : visitors) {
        if (v.passId == id) {
            found = true;
            continue;
        }
        file << v.passId << '|'
             << v.visitorName << '|'
             << v.patientName << '|'
             << v.relation << '|'
             << v.visitDate << '|'
             << v.entryTime << '\n';
    }
    file.close();

    if (found) {
        cout << "Visitor record deleted successfully.\n";
    } else {
        cout << "No visitor found with Pass ID " << id << ".\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << " HOSPITAL VISITOR PASS REGISTER\n";
        cout << "====================================\n";
        cout << "1. Add Visitor / Generate Pass\n";
        cout << "2. View All Visitors\n";
        cout << "3. Search Visitor\n";
        cout << "4. Delete Visitor Record\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Please enter a number from 1 to 5.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: addVisitor(); break;
            case 2: viewVisitors(); break;
            case 3: searchVisitor(); break;
            case 4: deleteVisitor(); break;
            case 5: cout << "\nThank you for using the system!\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}
