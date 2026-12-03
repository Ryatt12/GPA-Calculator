#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Stores information about a course.
class Course {
public:
    string name;
    int credits;
    char grade;

    // Converts letter grades to grade points.
    double getGradePoints() {
        switch (grade) {
            case 'A': return 4.0;
            case 'B': return 3.0;
            case 'C': return 2.0;
            case 'D': return 1.0;
            case 'F': return 0.0;
            default: throw "Invalid letter grade.";
        }
    }
};

// Stores student information and calculates GPA.
class Student {
public:
    string name;
    int courseCount;
    Course courses[10];

    void enterInformation() {
        cout << "Enter student name (one word): ";
        cin >> name;

        cout << "Number of courses (1-10): ";
        if (!(cin >> courseCount) || courseCount < 1 || courseCount > 10) {
            throw "Invalid number of courses.";
        }

        // Use a loop and pointer to enter course information.
        for (int i = 0; i < courseCount; i++) {
            Course* current = &courses[i];

            cout << "\nCourse " << i + 1 << endl;
            cout << "Course name (one word): ";
            cin >> current->name;

            cout << "Credit hours (1-6): ";
            if (!(cin >> current->credits) || current->credits < 1 || current->credits > 6) {
                throw "Invalid credit hours.";
            }

            cout << "Letter grade (A, B, C, D, F): ";
            if (!(cin >> current->grade)) {
                throw "Missing letter grade.";
            }
            current->getGradePoints();
        }
    }

    // Calculate total credit hours.
    int getTotalCredits() {
        int total = 0;
        for (int i = 0; i < courseCount; i++) {
            total += courses[i].credits;
        }
        return total;
    }

    // Calculate weighted GPA.
    double calculateGPA() {
        double totalPoints = 0;
        for (int i = 0; i < courseCount; i++) {
            totalPoints += courses[i].getGradePoints() * courses[i].credits;
        }
        return totalPoints / getTotalCredits();
    }

    // Display semester results.
    void displayResults() {
        cout << "\n===== SEMESTER RESULTS =====\n";
        cout << "Student: " << name << endl;
        for (int i = 0; i < courseCount; i++) {
            cout << courses[i].name << " - " << courses[i].credits
                 << " credits - Grade: " << courses[i].grade << endl;
        }
        cout << "Total courses: " << courseCount << endl;
        cout << "Total credit hours: " << getTotalCredits() << endl;
        cout << fixed << setprecision(2);
        cout << "Semester GPA: " << calculateGPA() << endl;
    }
};

int main() {
    char again;
    do {
        cout << "\n===== STUDENT GPA CALCULATOR =====\n";
        Student student;
        try {
            student.enterInformation();
            student.displayResults();
        }
        catch (const char* error) {
            cout << "Error: " << error << endl;
            return 1;
        }
        cout << "\nCalculate another GPA? (Y/N): ";
        if (!(cin >> again)) {
            return 0;
        }
    } while (again == 'Y' || again == 'y');
    return 0;
}
