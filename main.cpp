#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

// ================= STRUCTS =================

struct User {
    string username;
    string password;
};

struct Student {
    string name;
    int id;
};

// ================= GLOBAL DATA =================

vector<User> users;
vector<Student> students;

bool isLoggedIn = false;

// ================= LOAD USERS =================

void loadUsers() {
    ifstream file("users.txt");
    User u;

    while (file >> u.username >> u.password) {
        users.push_back(u);
    }

    file.close();
}

// ================= SAVE USERS =================

void saveUser(User u) {
    ofstream file("users.txt", ios::app);
    file << u.username << " " << u.password << endl;
    file.close();
}

// ================= REGISTER =================

void registerUser() {
    User u;

    cout << "\n=== REGISTER ===\n";
    cout << "Username: ";
    cin >> u.username;

    cout << "Password: ";
    cin >> u.password;

    saveUser(u);
    users.push_back(u);

    cout << "User registered successfully!\n";
}

// ================= LOGIN =================

bool loginUser() {
    string username, password;

    cout << "\n=== LOGIN ===\n";
    cout << "Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    for (auto u : users) {
        if (u.username == username && u.password == password) {
            isLoggedIn = true;
            cout << "Login successful!\n";
            return true;
        }
    }

    cout << "Invalid credentials!\n";
    return false;
}

// ================= LOAD STUDENTS =================

void loadStudents() {
    ifstream file("students.txt");
    Student s;

    while (file >> s.name >> s.id) {
        students.push_back(s);
    }

    file.close();
}

// ================= SAVE ALL STUDENTS =================

void saveStudents() {
    ofstream file("students.txt");

    for (auto s : students) {
        file << s.name << " " << s.id << endl;
    }

    file.close();
}

// ================= STUDENT FEATURES =================

void addStudent() {
    Student s;

    cout << "\nEnter name: ";
    cin >> s.name;

    cout << "Enter ID: ";
    cin >> s.id;

    students.push_back(s);
    saveStudents();

    cout << "Student added successfully!\n";
}

void showStudents() {
    cout << "\n=== STUDENTS LIST ===\n";

    if (students.empty()) {
        cout << "No students found.\n";
        return;
    }

    for (auto s : students) {
        cout << "Name: " << s.name
             << " | ID: " << s.id << endl;
    }
}

void searchStudent() {
    int id;

    cout << "\nEnter ID to search: ";
    cin >> id;

    for (auto s : students) {
        if (s.id == id) {
            cout << "Found: " << s.name << " | ID: " << s.id << endl;
            return;
        }
    }

    cout << "Student not found.\n";
}

void deleteStudent() {
    int id;

    cout << "\nEnter ID to delete: ";
    cin >> id;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].id == id) {
            students.erase(students.begin() + i);
            saveStudents();
            cout << "Deleted successfully!\n";
            return;
        }
    }

    cout << "Student not found.\n";
}

// ================= STUDENT MENU =================

void studentMenu() {
    if (!isLoggedIn) {
        cout << "You must login first!\n";
        return;
    }

    int choice;

    do {
        cout << "\n===== STUDENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Show Students\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
            addStudent();
        else if (choice == 2)
            showStudents();
        else if (choice == 3)
            searchStudent();
        else if (choice == 4)
            deleteStudent();

    } while (choice != 0);
}

// ================= MAIN =================

int main() {
    loadUsers();
    loadStudents();

    int choice;

    do {
        cout << "\n============================\n";
        cout << " STUDENT SYSTEM PRO\n";
        cout << "============================\n";

        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Student System\n";
        cout << "0. Exit\n";

        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
            registerUser();
        else if (choice == 2)
            loginUser();
        else if (choice == 3)
            studentMenu();

    } while (choice != 0);

    return 0;
}