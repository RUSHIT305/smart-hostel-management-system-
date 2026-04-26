#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Student {
public:
    int id;
    string name;
    int roomNo;
    float fees;
    bool paid;

    void input() {
        cout << "Enter ID: ";
        cin >> id;
        cout << "Enter Name: ";
        cin >> name;
        roomNo = -1;
        fees = 5000;
        paid = false;
    }

    void display() {
        cout << "ID: " << id
             << ", Name: " << name
             << ", Room: " << roomNo
             << ", Fees: " << fees
             << ", Status: " << (paid ? "Paid" : "Pending") << endl;
    }
};

class Room {
public:
    int roomNo;
    int capacity;
    int occupied;

    Room(int r, int c) {
        roomNo = r;
        capacity = c;
        occupied = 0;
    }

    bool isAvailable() {
        return occupied < capacity;
    }
};

class Hostel {
private:
    vector<Student> students;
    vector<Room> rooms;

public:
    Hostel() {
        rooms.push_back(Room(101, 2));
        rooms.push_back(Room(102, 2));
        rooms.push_back(Room(103, 3));
    }

    void addStudent() {
        Student s;
        s.input();
        students.push_back(s);
        saveToFile();
    }

    void showStudents() {
        for (auto &s : students)
            s.display();
    }

    void allocateRoom(int studentId) {
        for (auto &s : students) {
            if (s.id == studentId) {
                if (s.roomNo != -1) {
                    cout << "Already allocated!\n";
                    return;
                }
                for (auto &r : rooms) {
                    if (r.isAvailable()) {
                        s.roomNo = r.roomNo;
                        r.occupied++;
                        cout << "Room allocated: " << r.roomNo << endl;
                        saveToFile();
                        return;
                    }
                }
                cout << "No rooms available!\n";
                return;
            }
        }
        cout << "Student not found!\n";
    }

    void searchStudent(int id) {
        for (auto &s : students) {
            if (s.id == id) {
                s.display();
                return;
            }
        }
        cout << "Student not found!\n";
    }

    void payFees(int id) {
        for (auto &s : students) {
            if (s.id == id) {
                s.paid = true;
                cout << "Fees Paid Successfully!\n";
                saveToFile();
                return;
            }
        }
        cout << "Student not found!\n";
    }

    void saveToFile() {
        ofstream file("students.txt");
        for (auto &s : students) {
            file << s.id << " "
                 << s.name << " "
                 << s.roomNo << " "
                 << s.fees << " "
                 << s.paid << endl;
        }
        file.close();
    }

    void loadFromFile() {
        ifstream file("students.txt");
        if (!file) return;

        Student s;
        while (file >> s.id >> s.name >> s.roomNo >> s.fees >> s.paid) {
            students.push_back(s);
        }
        file.close();
    }
};

bool login() {
    string user, pass;
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    return (user == "admin" && pass == "1234");
}

int main() {
    Hostel h;
    h.loadFromFile();

    if (!login()) {
        cout << "Invalid login!\n";
        return 0;
    }

    int choice;
    do {
        cout << "\n===== Hostel Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Allocate Room\n";
        cout << "3. Show Students\n";
        cout << "4. Search Student\n";
        cout << "5. Pay Fees\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            h.addStudent();
            break;
        case 2: {
            int id;
            cout << "Enter Student ID: ";
            cin >> id;
            h.allocateRoom(id);
            break;
        }
        case 3:
            h.showStudents();
            break;
        case 4: {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            h.searchStudent(id);
            break;
        }
        case 5: {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            h.payFees(id);
            break;
        }
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 6);

    return 0;
}
