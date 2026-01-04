#include <iostream>
#include <fstream>
using namespace std;

class temp {
    string rollNum, name, fName, address, search;
    fstream file;

public:
    void addStu();
    void viewStu();
    void searchStu();
} obj;

int main() {
    char choice;

    while (true) {
        cout << "---------------------------" << endl;
        cout << "1- Add Student Record" << endl;
        cout << "2- View All Student Record" << endl;
        cout << "3- Search Student Record" << endl;
        cout << "4- Exit" << endl;
        cout << "---------------------------" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // clear newline before getline

        switch (choice) {
        case '1':
            obj.addStu();
            break;
        case '2':
            obj.viewStu();
            break;
        case '3':
            obj.searchStu();
            break;
        case '4':
            return 0;
        default:
            cout << "Invalid Choice...!" << endl;
        }
    }

    return 0; // safe exit
}

void temp::addStu() {
    cout << "Enter Student Roll Number :: ";
    getline(cin, rollNum);
    cout << "Enter Student Name :: ";
    getline(cin, name);
    cout << "Enter Student Father Name :: ";
    getline(cin, fName);
    cout << "Enter Student Address :: ";
    getline(cin, address);

    file.open("stuData.txt", ios::out | ios::app);
    file << rollNum << "" << name << "" << fName << "*" << address << "\n";
    file.close();

    cout << "Record added successfully!\n";
}

void temp::viewStu() {
    file.open("stuData.txt", ios::in);
    if (!file) {
        cout << "No records found.\n";
        return;
    }

    while (getline(file, rollNum, '*')) {
        getline(file, name, '*');
        getline(file, fName, '*');
        getline(file, address, '\n');

        cout << "\nStudent Roll Number :: " << rollNum << endl;
        cout << "Student Name :: " << name << endl;
        cout << "Student Father Name :: " << fName << endl;
        cout << "Student Address :: " << address << endl;
    }

    file.close();
}

void temp::searchStu() {
    cout << "Enter Student Roll Number :: ";
    getline(cin, search);

    file.open("stuData.txt", ios::in);
    if (!file) {
        cout << "No records found.\n";
        return;
    }

    bool found = false;
    while (getline(file, rollNum, '*')) {
        getline(file, name, '*');
        getline(file, fName, '*');
        getline(file, address, '\n');

        if (rollNum == search) {
            cout << "\nStudent Roll Number :: " << rollNum << endl;
            cout << "Student Name :: " << name << endl;
            cout << "Student Father Name :: " << fName << endl;
            cout << "Student Address :: " << address << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No record found with Roll Number " << search << endl;
    }

    file.close();
}