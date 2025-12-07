#include <iostream>
#include <fstream>
#include <string>
#include <conio.h>
#include <cstdio>
#include <limits>

using namespace std;

#define STUD_FILE "students.txt"
#define CRE_FILE  "credentials.txt"

string currentUser;
string currentRole;

string getMaskedPassword() {
    string pass;
    char ch;
    while ((ch = getch()) != 13) {
        if (ch == 8) {
            if (!pass.empty()) {
                pass.pop_back();
                cout << "\b \b";
            }
        } else {
            pass.push_back(ch);
            cout << "*";
        }
    }
    cout << "\n";
    return pass;
}

int login() {
    string u, p, r, dob, mob;
    string inUser, inPass, inDOB, inMob;
    int attempts = 3;

    while (attempts > 0) {
        cout << "USERNAME: ";
        cin >> inUser;

        cout << "PASSWORD: ";
        inPass = getMaskedPassword();

        ifstream fp(CRE_FILE);
        if (!fp) {
            cout << "Credential file missing!\n";
            return 0;
        }

        bool userFound = false;

        while (fp >> u >> p >> r >> dob >> mob) {
            if (inUser == u) {
                userFound = true;

                if (inPass == p) {
                    currentUser = u;
                    currentRole = r;
                    return 1;
                } else {
                    cout << "\nWrong password!\n";
                    cout << "Enter your Mobile Number: ";
                    cin >> inMob;

                    if (inMob == mob) {
                        cout << "\nMobile matched! Logging in.\n";
                        currentUser = u;
                        currentRole = r;
                        return 1;
                    }

                    cout << "Enter your DOB (dd-mm-yyyy): ";
                    cin >> inDOB;

                    if (inDOB == dob) {
                        cout << "\nDOB matched! Logging in.\n";
                        currentUser = u;
                        currentRole = r;
                        return 1;
                    }

                    cout << "Access Denied!\n";
                    return 0;
                }
            }
        }

        fp.close();

        if (!userFound) {
            attempts--;
            cout << "\nINVALID USERNAME! Attempts left: " << attempts << "\n";
        }
    }

    return 0;
}

void addStudent() {
    int roll, year;
    string name, course;
    float cgpa;

    cout << "Roll No: ";
    cin >> roll;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Name: ";
    getline(cin, name);

    cout << "Year (1-4): ";
    cin >> year;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Course: ";
    getline(cin, course);

    cout << "CGPA: ";
    cin >> cgpa;

    ofstream fp(STUD_FILE, ios::app);
    fp << roll << " " << name << " " << year << " " << course << " " << cgpa << "\n";
    fp.close();

    cout << "Student added!\n";
}

void displayStudents() {
    ifstream fp(STUD_FILE);
    if (!fp) {
        cout << "No student file found!\n";
        return;
    }

    int roll, year;
    string name, course;
    float cgpa;

    cout << "\nRoll\tName\tYear\tCourse\tCGPA\n";
    cout << "---------------------------------------------\n";

    while (fp >> roll >> name >> year >> course >> cgpa) {
        cout << roll << "\t" << name << "\t" << year << "\t" << course << "\t" << cgpa << "\n";
    }

    fp.close();
}

void searchStudent() {
    int findRoll;
    cout << "Enter roll to search: ";
    cin >> findRoll;

    ifstream fp(STUD_FILE);
    if (!fp) {
        cout << "No student file!\n";
        return;
    }

    int roll, year;
    string name, course;
    float cgpa;

    while (fp >> roll >> name >> year >> course >> cgpa) {
        if (roll == findRoll) {
            cout << "Found: " << roll << " " << name << " " << year << " " << course << " " << cgpa << "\n";
            fp.close();
            return;
        }
    }

    fp.close();
    cout << "Student not found!\n";
}

void deleteStudent() {
    int delRoll;
    cout << "Enter roll to delete: ";
    cin >> delRoll;

    ifstream fp(STUD_FILE);
    ofstream temp("temp.txt");

    int roll, year;
    string name, course;
    float cgpa;
    bool found = false;

    while (fp >> roll >> name >> year >> course >> cgpa) {
        if (roll != delRoll) {
            temp << roll << " " << name << " " << year << " " << course << " " << cgpa << "\n";
        } else {
            found = true;
        }
    }

    fp.close();
    temp.close();

    remove(STUD_FILE);
    rename("temp.txt", STUD_FILE);

    if (found) cout << "Student deleted!\n";
    else cout << "Roll not found!\n";
}

void updateStudent() {
    int updateRoll;
    cout << "Enter roll to update: ";
    cin >> updateRoll;

    ifstream fp(STUD_FILE);
    ofstream temp("temp.txt");

    int roll, year;
    string name, course;
    float cgpa;
    bool found = false;

    while (fp >> roll >> name >> year >> course >> cgpa) {
        if (roll == updateRoll) {
            found = true;

            string newName, newCourse;
            int newYear;
            float newCgpa;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "New Name: ";
            getline(cin, newName);
            cout << "New Year: ";
            cin >> newYear;
            cin.ignore();
            cout << "New Course: ";
            getline(cin, newCourse);
            cout << "New CGPA: ";
            cin >> newCgpa;

            temp << roll << " " << newName << " " << newYear << " " << newCourse << " " << newCgpa << "\n";
        } else {
            temp << roll << " " << name << " " << year << " " << course << " " << cgpa << "\n";
        }
    }

    fp.close();
    temp.close();

    remove(STUD_FILE);
    rename("temp.txt", STUD_FILE);

    if (found) cout << "Student updated!\n";
    else cout << "Roll not found!\n";
}

void adminMenu() {
    int c;
    while (true) {
        cout << "\nADMIN MENU\n1.Add\n2.Display\n3.Search\n4.Update\n5.Delete\n6.Logout\n";
        cin >> c;

        if (c == 1) addStudent();
        else if (c == 2) displayStudents();
        else if (c == 3) searchStudent();
        else if (c == 4) updateStudent();
        else if (c == 5) deleteStudent();
        else return;
    }
}

void staffMenu() {
    int c;
    while (true) {
        cout << "\nSTAFF MENU\n1.Add\n2.Display\n3.Search\n4.Update\n5.Logout\n";
        cin >> c;

        if (c == 1) addStudent();
        else if (c == 2) displayStudents();
        else if (c == 3) searchStudent();
        else if (c == 4) updateStudent();
        else return;
    }
}

void guestMenu() {
    int c;
    while (true) {
        cout << "\nGUEST MENU\n1.Display\n2.Search\n3.Logout\n";
        cin >> c;

        if (c == 1) displayStudents();
        else if (c == 2) searchStudent();
        else return;
    }
}

int main() {
    if (!login()) {
        cout << "Login Failed!\n";
        return 0;
    }

    cout << "Logged in as: " << currentRole << "\n";

    if (currentRole == "admin") adminMenu();
    else if (currentRole == "staff") staffMenu();
    else guestMenu();

    return 0;
}
