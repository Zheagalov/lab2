#include "Student.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <limits>
#include <regex>
#include <memory>
using namespace std;

int readInt() {
    int x;
    if (!(cin >> x)) throw runtime_error("Enter an integer");
    return x;
}

void sortStudents(STUDENT* a, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j].average() > a[j + 1].average()) {
                STUDENT temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

void processFile() {
    string filename;
    cout << "File name: ";
    getline(cin >> ws, filename);
    ifstream file(filename);
    if (!file) throw runtime_error("Cannot open file");
    string line;
    regex pattern("(^|[^0-9])([1-9][0-9])([^0-9]|$)");
    bool found = false;
    while (getline(file, line)) {
        istringstream stream(line);
        string word;
        while (stream >> word) {
            if (regex_search(word, pattern)) {
                cout << line << endl;
                found = true;
                break;
            }
        }
    }
    if (!found) cout << "No matching lines\n";
}

int main() {
    unique_ptr<STUDENT[]> students;
    int n = 0;
    while (true) {
        cout << "\n1. Add student\n2. Edit student\n3. Delete student\n4. Show all students\n5. Find students with grade 2\n6. Process text file\n0. Exit\nChoice: ";
        try {
            int choice = readInt();
            if (choice == 0) break;
            switch (choice) {
                case 1: {
                    cout << "Position (1 to " << n + 1 << "): ";
                    int pos = readInt() - 1;
                    if (pos < 0 || pos > n) throw out_of_range("Invalid position");
                    STUDENT s;
                    cin >> s;
                    unique_ptr<STUDENT[]> next(new STUDENT[n + 1]);
                    for (int i = 0; i < pos; i++) next[i] = students[i];
                    next[pos] = s;
                    for (int i = pos; i < n; i++) next[i + 1] = students[i];
                    students.swap(next);
                    n++;
                    sortStudents(students.get(), n);
                    break;
                }
                case 2: {
                    cout << "Student number: ";
                    int pos = readInt() - 1;
                    if (pos < 0 || pos >= n) throw out_of_range("Invalid student number");
                    cout << "1. Name\n2. Group\n3. Subject\n4. Grade\n5. All fields\nChoice: ";
                    int field = readInt();
                    string value;
                    if (field == 1) {
                        cout << "New name: ";
                        getline(cin >> ws, value);
                        students[pos].setName(value);
                    } else if (field == 2) {
                        cout << "New group: ";
                        getline(cin >> ws, value);
                        students[pos].setGroup(value);
                    } else if (field == 3) {
                        cout << "Subject number: ";
                        int index = readInt() - 1;
                        cout << "New subject: ";
                        getline(cin >> ws, value);
                        students[pos].setSubject(index, value);
                    } else if (field == 4) {
                        cout << "Subject number: ";
                        int index = readInt() - 1;
                        cout << "New grade: ";
                        students[pos].setGrade(index, readInt());
                    } else if (field == 5) {
                        cin >> students[pos];
                    } else throw invalid_argument("Invalid field");
                    sortStudents(students.get(), n);
                    break;
                }
                case 3: {
                    cout << "Student number: ";
                    int pos = readInt() - 1;
                    if (pos < 0 || pos >= n) throw out_of_range("Invalid student number");
                    unique_ptr<STUDENT[]> next(new STUDENT[n - 1]);
                    for (int i = 0, j = 0; i < n; i++) if (i != pos) next[j++] = students[i];
                    students.swap(next);
                    n--;
                    break;
                }
                case 4: {
                    if (n == 0) cout << "No students\n";
                    for (int i = 0; i < n; i++) cout << "\nStudent " << i + 1 << "\n" << students[i];
                    break;
                }
                case 5: {
                    bool found = false;
                    for (int i = 0; i < n; i++) {
                        if (students[i].hasBadGrade()) {
                            cout << students[i].getName() << " | " << students[i].getGroup() << endl;
                            found = true;
                        }
                    }
                    if (!found) cout << "No students with grade 2\n";
                    break;
                }
                case 6: processFile(); break;
                default: throw invalid_argument("Invalid menu choice");
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), 10);
        }
    }
    return 0;
}
