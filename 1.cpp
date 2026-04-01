#include <iostream>
#include <string>
using namespace std;

class Student {
private:
    string name;
    int rollNo;
    int* marks;
    int numSubjects;
    static int totalStudents;
    static int totalMarks;

public:
    // Parameterized Constructor
    Student(string n, int r, int m[], int subjects) {
        name = n;
        rollNo = r;
        numSubjects = subjects;
        marks = new int[numSubjects];
        for (int i = 0; i < numSubjects; i++) {
            marks[i] = m[i];
            totalMarks += marks[i];
        }
        totalStudents++;
    }

    // Deep Copy Constructor
    Student(const Student& s) {
        name = s.name;
        rollNo = s.rollNo;
        numSubjects = s.numSubjects;
        marks = new int[numSubjects];
        for (int i = 0; i < numSubjects; i++) {
            marks[i] = s.marks[i];
            totalMarks += marks[i];
        }
        totalStudents++;
    }

    ~Student() {
        delete[] marks;
    }

    void setMark(int index, int value) {
        if (index >= 0 && index < numSubjects) {
            totalMarks -= marks[index];
            marks[index] = value;
            totalMarks += value;
        }
    }

    void display() const {
        cout << "Name: " << name
             << ", Roll No: " << rollNo
             << ", Marks: ";
        for (int i = 0; i < numSubjects; i++)
            cout << marks[i] << " ";
        cout << endl;
    }

    static int getTotalStudents() { return totalStudents; }
    static int getTotalMarks()    { return totalMarks; }
};

int Student::totalStudents = 0;
int Student::totalMarks    = 0;

int main() {
    int m1[] = {85, 90, 80};
    int m2[] = {75, 70, 65};

    Student s1("Alice", 1, m1, 3);
    Student s2("Bob",   2, m2, 3);
    Student s3(s1);         // Deep copy
    s3.setMark(0, 95);      // Modify copy only

    cout << "Student 1: "; s1.display();
    cout << "Student 2: "; s2.display();
    cout << "Student 3 (Deep Copy of Student 1): "; s3.display();

    cout << "\nTotal number of students: " << Student::getTotalStudents() << endl;
    cout << "Total marks of all students: " << Student::getTotalMarks()   << endl;

    return 0;
}