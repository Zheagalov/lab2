#include "Student.h"
#include <stdexcept>
using namespace std;
STUDENT::STUDENT() : subjects(nullptr), grades(nullptr), count(0) { cout << "STUDENT: Default constructor\n"; }
STUDENT::STUDENT(string n, string g, int c) : name(n), group(g), subjects(nullptr), grades(nullptr), count(0) { setCount(c); cout << "STUDENT: Parameterized constructor\n"; }
STUDENT::STUDENT(const STUDENT& other) : STUDENT() { *this = other; cout << "STUDENT: Copy constructor\n"; }
STUDENT::~STUDENT() { delete[] subjects; delete[] grades; cout << "STUDENT: Destructor\n"; }
STUDENT& STUDENT::operator=(const STUDENT& other) {
    if (this != &other) {
        name = other.name; group = other.group;
        setCount(other.count);
        for (int i = 0; i < count; i++) { subjects[i] = other.subjects[i]; grades[i] = other.grades[i]; }
    }
    return *this;
}
void STUDENT::setName(const string& value) { name = value; }
void STUDENT::setGroup(const string& value) { group = value; }
void STUDENT::setCount(int value) {
    if (value < 0) throw invalid_argument("Invalid subject count");
    string* ns = new string[value];
    int* ng = nullptr;
    try { ng = new int[value]{}; } catch (...) { delete[] ns; throw; }
    delete[] subjects; delete[] grades;
    subjects = ns; grades = ng; count = value;
}
void STUDENT::setSubject(int index, const string& value) {
    if (index < 0 || index >= count) throw out_of_range("Invalid index");
    subjects[index] = value;
}
void STUDENT::setGrade(int index, int value) {
    if (index < 0 || index >= count) throw out_of_range("Invalid index");
    if (value < 2 || value > 5) throw invalid_argument("Grade must be from 2 to 5");
    grades[index] = value;
}
string STUDENT::getName() const { return name; }
string STUDENT::getGroup() const { return group; }
int STUDENT::getCount() const { return count; }
string STUDENT::getSubject(int index) const {
    if (index < 0 || index >= count) throw out_of_range("Invalid index");
    return subjects[index];
}
int STUDENT::getGrade(int index) const {
    if (index < 0 || index >= count) throw out_of_range("Invalid index");
    return grades[index];
}
double STUDENT::average() const {
    if (count == 0) return 0;
    double sum = 0;
    for (int i = 0; i < count; i++) sum += grades[i];
    return sum / count;
}
bool STUDENT::hasBadGrade() const {
    for (int i = 0; i < count; i++) if (grades[i] == 2) return true;
    return false;
}
istream& operator>>(istream& in, STUDENT& s) {
    STUDENT temp;
    string value; int n;
    cout << "Student name: ";
    if (!getline(in >> ws, value)) throw runtime_error("Invalid name");
    temp.setName(value);
    cout << "Group: ";
    if (!getline(in >> ws, value)) throw runtime_error("Invalid group");
    temp.setGroup(value);
    cout << "Number of subjects: ";
    if (!(in >> n) || n <= 0) throw invalid_argument("Invalid subject count");
    temp.setCount(n);
    for (int i = 0; i < n; i++) {
        string subject; int grade;
        cout << "Subject: ";
        if (!getline(in >> ws, subject)) throw runtime_error("Invalid subject");
        cout << "Grade: ";
        if (!(in >> grade)) throw runtime_error("Invalid grade");
        temp.setSubject(i, subject);
        temp.setGrade(i, grade);
    }
    s = temp;
    return in;
}
ostream& operator<<(ostream& out, const STUDENT& s) {
    out << "Name: " << s.name << "\nGroup: " << s.group << "\n";
    for (int i = 0; i < s.count; i++) out << s.subjects[i] << ": " << s.grades[i] << "\n";
    out << "Average: " << s.average() << "\n";
    return out;
}
