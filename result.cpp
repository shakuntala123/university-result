#include <bits/stdc++.h>
using namespace std;

/* ===================== SUBJECT ===================== */
class Subject {
public:
    string name;
    int marks;
    int credits;

    Subject() {}
    Subject(string n, int m, int c) : name(n), marks(m), credits(c) {}
};

/* ===================== SEMESTER ===================== */
class Semester {
public:
    int semNo;
    vector<Subject> subjects;

    Semester() {}
    Semester(int s) : semNo(s) {}

    void addSubject(const string& name, int marks, int credits) {
        subjects.emplace_back(name, marks, credits);
    }

    double calculateSGPA() const {
        double totalPoints = 0, totalCredits = 0;
        for (const auto& s : subjects) {
            double gradePoint = s.marks / 10.0;
            totalPoints += gradePoint * s.credits;
            totalCredits += s.credits;
        }
        return totalCredits == 0 ? 0 : totalPoints / totalCredits;
    }
};

/* ===================== STUDENT ===================== */
class Student {
public:
    int roll;
    string name, department;
    map<int, Semester> semesters;

    Student() {}
    Student(int r, string n, string d) : roll(r), name(n), department(d) {}

    void addSubject(int sem, const string& sub, int marks, int credits) {
        semesters[sem].semNo = sem;
        semesters[sem].addSubject(sub, marks, credits);
    }

    double calculateCGPA() const {
        double sum = 0;
        for (const auto& s : semesters)
            sum += s.second.calculateSGPA();
        return semesters.empty() ? 0 : sum / semesters.size();
    }

    void display() const {
        cout << "\nRoll No: " << roll
             << "\nName: " << name
             << "\nDepartment: " << department << "\n";

        for (const auto& p : semesters) {
            cout << "Semester " << p.first
                 << " SGPA: " << fixed << setprecision(2)
                 << p.second.calculateSGPA() << "\n";
        }

        cout << "CGPA: " << fixed << setprecision(2)
             << calculateCGPA() << "\n";
    }
};

/* ===================== UNIVERSITY MANAGER ===================== */
class UniversityManager {
private:
    unordered_map<int, Student> students;
    const string filename = "students.txt";

public:
    UniversityManager() { loadFromFile(); }
    ~UniversityManager() { saveToFile(); }

    /* -------- MENU OPERATIONS -------- */
    void addStudent() {
        int roll;
        string name, dept;

        cout << "Enter Roll No: ";
        cin >> roll;
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Department: ";
        getline(cin, dept);

        students[roll] = Student(roll, name, dept);
        cout << "Student added successfully!\n";
    }

    void addMarks() {
        int roll, sem, marks, credits;
        string subject;

        cout << "Enter Roll No: ";
        cin >> roll;

        if (!students.count(roll)) {
            cout << "Student not found!\n";
            return;
        }

        cout << "Enter Semester: ";
        cin >> sem;
        cin.ignore();

        cout << "Enter Subject Name: ";
        getline(cin, subject);

        cout << "Enter Marks: ";
        cin >> marks;

        cout << "Enter Credits: ";
        cin >> credits;

        students[roll].addSubject(sem, subject, marks, credits);
        cout << "Marks added successfully!\n";
    }

    void viewStudent() const {
        int roll;
        cout << "Enter Roll No: ";
        cin >> roll;

        auto it = students.find(roll);
        if (it != students.end())
            it->second.display();
        else
            cout << "Student not found!\n";
    }

    void viewAll() const {
        for (const auto& p : students)
            p.second.display();
    }

    /* -------- FILE HANDLING -------- */
    void saveToFile() const {
        ofstream out(filename);
        for (const auto& p : students) {
            const Student& s = p.second;
            out << s.roll << "|" << s.name << "|" << s.department << "\n";

            for (const auto& sem : s.semesters) {
                out << sem.first << "\n";
                for (const auto& sub : sem.second.subjects)
                    out << sub.name << "," << sub.marks << "," << sub.credits << "\n";
                out << "END\n";
            }
            out << "STUDENT_END\n";
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in(filename);
        if (!in) return;

        while (true) {
            int roll;
            string name, dept;
            char sep;

            if (!(in >> roll)) break;
            in >> sep;
            getline(in, name, '|');
            getline(in, dept);

            Student s(roll, name, dept);
            while (true) {
                string line;
                getline(in, line);
                if (line == "STUDENT_END") break;

                int sem = stoi(line);
                while (true) {
                    getline(in, line);
                    if (line == "END") break;

                    stringstream ss(line);
                    string sub;
                    int m, c;
                    getline(ss, sub, ',');
                    ss >> m >> sep >> c;
                    s.addSubject(sem, sub, m, c);
                }
            }
            students[roll] = s;
        }
        in.close();
    }

    /* -------- MENU -------- */
    void menu() {
        int choice;
        do {
            cout << "\n--- University Result Management System ---\n";
            cout << "1. Add Student\n";
            cout << "2. Add Marks\n";
            cout << "3. View Student Result\n";
            cout << "4. View All Results\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: addStudent(); break;
                case 2: addMarks(); break;
                case 3: viewStudent(); break;
                case 4: viewAll(); break;
                case 5: cout << "Exiting...\n"; break;
                default: cout << "Invalid choice!\n";
            }
        } while (choice != 5);
    }
};

/* ===================== MAIN ===================== */
int main() {
    UniversityManager manager;
    manager.menu();
    return 0;
}
