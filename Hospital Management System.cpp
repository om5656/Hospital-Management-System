#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;


class Expenditure {
public:
    string description;
    double amount;

    Expenditure() {
        description = "";
        amount = 0.0;
    }

    Expenditure(string desc, double amt) {
        description = desc;
        amount = amt;
    }
};

class Patient {
public:
    int recordNumber;
    string name;
    string address;
    int age;
    char sex;
    string diseaseDescription;
    int specialistRoomNumber;
    string serviceType;
    string date;
    double totalDeposited;
    vector<Expenditure> expenditures;

    // Constructor
    Patient() {
        recordNumber = 0;
        name = "";
        address = "";
        age = 0;
        sex = 'M';
        diseaseDescription = "";
        specialistRoomNumber = 0;
        serviceType = "";
        date = "";
        totalDeposited = 0.0;
    }

    double getTotalCharge() {
        double total = 0;
        for (int i = 0; i < expenditures.size(); i++) {
            total += expenditures[i].amount;
        }
        return total;
    }

    double getMoneyToReturn() {
        return totalDeposited - getTotalCharge();
    }

    void displayInfo() {
        cout << "\n------------------------------------------" << endl;
        cout << "Record Number  : " << recordNumber << endl;
        cout << "Name           : " << name << endl;
        cout << "Address        : " << address << endl;
        cout << "Age            : " << age << endl;
        cout << "Sex            : " << sex << endl;
        cout << "Disease        : " << diseaseDescription << endl;
        cout << "Room Number    : " << specialistRoomNumber << endl;
        cout << "Service Type   : " << serviceType << endl;
        cout << "Date           : " << date << endl;
        cout << "------------------------------------------" << endl;
    }

    void displayFinancial() {
        cout << "\n--- Financial Records ---" << endl;
        cout << "List of Expenditures:" << endl;
        for (int i = 0; i < expenditures.size(); i++) {
            cout << i + 1 << ") " << expenditures[i].description
                 << "   Rs." << fixed << setprecision(2) << expenditures[i].amount << endl;
        }
        cout << "\nTotal Charge    = Rs." << fixed << setprecision(2) << getTotalCharge() << endl;
        cout << "Total Deposited = Rs." << fixed << setprecision(2) << totalDeposited << endl;
        cout << "Money to Return = Rs." << fixed << setprecision(2) << getMoneyToReturn() << endl;
    }
};


class Hospital {
private:
    vector<Patient> patients;
    int nextRecordNumber;
    string todayDate;
    string filename;

public:
    Hospital() {
        nextRecordNumber = 1;
        filename = "patients.txt";
        loadFromFile();
    }

    void setDate(string date) {
        todayDate = date;
    }

    void saveToFile() {
        ofstream file(filename.c_str());
        if (!file) {
            cout << "Error opening file!" << endl;
            return;
        }
        file << nextRecordNumber << "\n";
        file << patients.size() << "\n";
        for (int i = 0; i < patients.size(); i++) {
            Patient p = patients[i];
            file << p.recordNumber << "\n";
            file << p.name << "\n";
            file << p.address << "\n";
            file << p.age << "\n";
            file << p.sex << "\n";
            file << p.diseaseDescription << "\n";
            file << p.specialistRoomNumber << "\n";
            file << p.serviceType << "\n";
            file << p.date << "\n";
            file << p.totalDeposited << "\n";
            file << p.expenditures.size() << "\n";
            for (int j = 0; j < p.expenditures.size(); j++) {
                file << p.expenditures[j].description << "\n";
                file << p.expenditures[j].amount << "\n";
            }
        }
        file.close();
    }

    void loadFromFile() {
        ifstream file(filename.c_str());
        if (!file) {
            nextRecordNumber = 1;
            return;
        }
        int size;
        file >> nextRecordNumber;
        file >> size;
        file.ignore();
        for (int i = 0; i < size; i++) {
            Patient p;
            getline(file, p.name);
            string temp;
            file.seekg(0);
            break;
        }
        file.close();
        loadPatientsSimple();
    }

    void loadPatientsSimple() {
        patients.clear();
        ifstream file(filename.c_str());
        if (!file) return;

        file >> nextRecordNumber;
        int size;
        file >> size;
        file.ignore();

        for (int i = 0; i < size; i++) {
            Patient p;
            file >> p.recordNumber;
            file.ignore();
            getline(file, p.name);
            getline(file, p.address);
            file >> p.age >> p.sex;
            file.ignore();
            getline(file, p.diseaseDescription);
            file >> p.specialistRoomNumber;
            file.ignore();
            getline(file, p.serviceType);
            getline(file, p.date);
            file >> p.totalDeposited;
            int expSize;
            file >> expSize;
            file.ignore();
            for (int j = 0; j < expSize; j++) {
                Expenditure e;
                getline(file, e.description);
                file >> e.amount;
                file.ignore();
                p.expenditures.push_back(e);
            }
            patients.push_back(p);
        }
        file.close();
    }

    void showSpecialists() {
        cout << "\n  :Specialists:          Room No." << endl;
        cout << "  ----------------       ----------" << endl;
        cout << "  1. General Physician   201, 202" << endl;
        cout << "  2. E.N.T               302" << endl;
        cout << "  3. Cardiologist        509" << endl;
        cout << "  4. Dermatologist       406" << endl;
        cout << "  5. Pediatrician        308" << endl;
        cout << "  6. EYE Specialist      102" << endl;
        cout << "  7. Nephrologist        109" << endl;
        cout << "  8. General Surgeon     407, 408" << endl;
        cout << "  9. Acupuncturist       123, 119" << endl;
    }

    void addPatient() {
        Patient p;
        p.recordNumber = nextRecordNumber;
        p.date = todayDate;

        cout << "\n1. O.P.D Service" << endl;
        cout << "2. Emergency Service" << endl;
        cout << "Choose service type (1 or 2): ";
        int choice;
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            p.serviceType = "OPD";
            cout << "\n=== ADDING NEW O.P.D. PATIENT RECORD ===" << endl;
        } else {
            p.serviceType = "Emergency";
            cout << "\n=== ADDING NEW EMERGENCY PATIENT RECORD ===" << endl;
        }

        showSpecialists();

        cout << "\nRecord of patient no: " << p.recordNumber << endl;
        cout << "Name    : ";
        getline(cin, p.name);
        cout << "Address : ";
        getline(cin, p.address);
        cout << "Age     : ";
        cin >> p.age;
        cout << "Sex (M/F): ";
        cin >> p.sex;
        cin.ignore();
        cout << "Disease Description: ";
        getline(cin, p.diseaseDescription);
        cout << "Specialist Room Number: ";
        cin >> p.specialistRoomNumber;
        cin.ignore();

        double charge;
        if (p.serviceType == "OPD") {
            charge = 200.0;
            p.expenditures.push_back(Expenditure("O.P.D. charge", charge));
        } else {
            charge = 500.0;
            p.expenditures.push_back(Expenditure("Emergency charge", charge));
        }
        p.totalDeposited = charge;

        patients.push_back(p);
        nextRecordNumber++;
        saveToFile();

        cout << "\nPatient record added successfully!" << endl;
        cout << "Patient Record Number: " << p.recordNumber << endl;
    }

    void searchOrEditPatient() {
        cout << "\n1. Search by Record Number" << endl;
        cout << "2. Search by Full Name" << endl;
        cout << "Choose option: ";
        int choice;
        cin >> choice;
        cin.ignore();

        int foundIndex = -1;

        if (choice == 1) {
            cout << "Enter Record Number: ";
            int num;
            cin >> num;
            cin.ignore();
            for (int i = 0; i < patients.size(); i++) {
                if (patients[i].recordNumber == num) {
                    foundIndex = i;
                    break;
                }
            }
        } else {
            cout << "Enter Full Name: ";
            string searchName;
            getline(cin, searchName);
            for (int i = 0; i < patients.size(); i++) {
                if (patients[i].name == searchName) {
                    foundIndex = i;
                    break;
                }
            }
        }

        if (foundIndex == -1) {
            cout << "\nNo records available for the given information." << endl;
            return;
        }

        patients[foundIndex].displayInfo();
        patients[foundIndex].displayFinancial();

        cout << "\nDo you want to edit this record? (y/n): ";
        char editChoice;
        cin >> editChoice;
        cin.ignore();

        if (editChoice == 'y' || editChoice == 'Y') {
            Patient &p = patients[foundIndex];
            cout << "New Name (current: " << p.name << "): ";
            string newName;
            getline(cin, newName);
            if (!newName.empty()) p.name = newName;

            cout << "New Address (current: " << p.address << "): ";
            string newAddress;
            getline(cin, newAddress);
            if (!newAddress.empty()) p.address = newAddress;

            cout << "New Disease Description (current: " << p.diseaseDescription << "): ";
            string newDisease;
            getline(cin, newDisease);
            if (!newDisease.empty()) p.diseaseDescription = newDisease;

            saveToFile();
            cout << "\nRecord updated successfully!" << endl;
        }
    }

    void listRecords() {
        if (patients.empty()) {
            cout << "\nNo patient records found." << endl;
            return;
        }

        cout << "\n1. Records in Alphabetical Order" << endl;
        cout << "2. Records of Emergency Patients" << endl;
        cout << "3. Records of O.P.D. Patients" << endl;
        cout << "4. Records of Patients on a Particular Date" << endl;
        cout << "Choose option: ";
        int choice;
        cin >> choice;
        cin.ignore();

        vector<Patient> filtered;

        if (choice == 1) {
            filtered = patients;
            for (int i = 0; i < filtered.size() - 1; i++) {
                for (int j = 0; j < filtered.size() - i - 1; j++) {
                    if (filtered[j].name > filtered[j + 1].name) {
                        Patient temp = filtered[j];
                        filtered[j] = filtered[j + 1];
                        filtered[j + 1] = temp;
                    }
                }
            }
            cout << "\n=== All Patients (Alphabetical Order) ===" << endl;
        } else if (choice == 2) {
            for (int i = 0; i < patients.size(); i++) {
                if (patients[i].serviceType == "Emergency") {
                    filtered.push_back(patients[i]);
                }
            }
            cout << "\n=== Emergency Patients ===" << endl;
        } else if (choice == 3) {
            for (int i = 0; i < patients.size(); i++) {
                if (patients[i].serviceType == "OPD") {
                    filtered.push_back(patients[i]);
                }
            }
            cout << "\n=== O.P.D. Patients ===" << endl;
        } else if (choice == 4) {
            cout << "Enter Date (yyyy/mm/dd): ";
            string searchDate;
            getline(cin, searchDate);
            for (int i = 0; i < patients.size(); i++) {
                if (patients[i].date == searchDate) {
                    filtered.push_back(patients[i]);
                }
            }
            cout << "\n=== Patients on " << searchDate << " ===" << endl;
        }

        if (filtered.empty()) {
            cout << "No records found." << endl;
            return;
        }

        for (int i = 0; i < filtered.size(); i++) {
            filtered[i].displayInfo();
            filtered[i].displayFinancial();
            cout << "\nPress Enter for next record...";
            cin.get();
        }
    }

    void deletePatient() {
        cout << "\nEnter Patient Record Number to delete: ";
        int num;
        cin >> num;
        cin.ignore();

        int foundIndex = -1;
        for (int i = 0; i < patients.size(); i++) {
            if (patients[i].recordNumber == num) {
                foundIndex = i;
                break;
            }
        }

        if (foundIndex == -1) {
            cout << "\nNo record found with that number." << endl;
            return;
        }

        patients[foundIndex].displayInfo();
        patients[foundIndex].displayFinancial();

        cout << "\nPress Enter to delete this record or type 'cancel' to go back: ";
        string confirm;
        getline(cin, confirm);

        if (confirm.empty()) {
            patients.erase(patients.begin() + foundIndex);
            saveToFile();
            cout << "\nRecord deleted successfully!" << endl;
        } else {
            cout << "Deletion cancelled." << endl;
        }
    }

    void showWelcome() {
        cout << "***********************************************" << endl;
        cout << "*                                             *" << endl;
        cout << "*           HOSPITAL MANAGEMENT SYSTEM       *" << endl;
        cout << "*               ALKA HOSPITAL                *" << endl;
        cout << "*                                             *" << endl;
        cout << "***********************************************" << endl;
        cout << "\nEnter today's Date (yyyy/mm/dd): ";
        cin >> todayDate;
        cin.ignore();
    }

    void showMenu() {
        cout << "\n===============================================" << endl;
        cout << "           ALKA HOSPITAL - MAIN MENU          " << endl;
        cout << "===============================================" << endl;
        cout << "Enter the corresponding number:" << endl;
        cout << "1. Add new patient record" << endl;
        cout << "2. Search or edit record" << endl;
        cout << "3. Know the records of patients" << endl;
        cout << "4. Delete the records" << endl;
        cout << "5. Exit from the program" << endl;
        cout << "===============================================" << endl;
        cout << "Your choice: ";
    }

    void run() {
        showWelcome();
        int choice;
        do {
            showMenu();
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1:
                    addPatient();
                    break;
                case 2:
                    searchOrEditPatient();
                    break;
                case 3:
                    listRecords();
                    break;
                case 4:
                    deletePatient();
                    break;
                case 5:
                    cout << "\nThank you for using Hospital Management System!" << endl;
                    break;
                default:
                    cout << "\nInvalid choice! Please try again." << endl;
            }
        } while (choice != 5);
    }
};


int main() {
    Hospital hospital;
    hospital.run();
    return 0;
}
