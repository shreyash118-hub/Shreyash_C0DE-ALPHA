/*
 * CodeAlpha_CGPACalculator
 * Task 1: CGPA Calculator
 *
 * Takes the number of courses, then for each course takes the letter grade
 * and credit hours, computes total credits, total grade points, semester
 * GPA and overall CGPA, and displays a full report.
 */

#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>
#include <cctype>

using namespace std;

// Convert a letter grade to its grade point value (4.0 scale)
double gradeToPoint(char grade) {
    grade = toupper(grade);
    switch (grade) {
        case 'A': return 4.0;
        case 'B': return 3.0;
        case 'C': return 2.0;
        case 'D': return 1.0;
        case 'F': return 0.0;
        default:  return -1.0; // invalid
    }
}

// Read a positive integer safely
int readPositiveInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0) {
            return value;
        }
        cout << "Invalid input. Please enter a positive whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Read a positive double (credit hours)
double readPositiveDouble(const string &prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0) {
            return value;
        }
        cout << "Invalid input. Please enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Read a valid letter grade (A, B, C, D, F)
char readGrade(const string &prompt) {
    char grade;
    while (true) {
        cout << prompt;
        cin >> grade;
        double point = gradeToPoint(grade);
        if (point >= 0.0) {
            return toupper(grade);
        }
        cout << "Invalid grade. Please enter one of A, B, C, D, F.\n";
    }
}

struct Course {
    string name;
    char grade;
    double creditHours;
    double gradePoints; // grade point value * credit hours
};

int main() {
    cout << "========================================\n";
    cout << "         CGPA CALCULATOR\n";
    cout << "========================================\n\n";

    double overallTotalCredits = 0.0;
    double overallTotalGradePoints = 0.0;
    int semesterNumber = 1;
    char continueChoice;

    do {
        cout << "\n----- Semester " << semesterNumber << " -----\n";
        int numCourses = readPositiveInt("Enter the number of courses this semester: ");

        vector<Course> courses;
        double semesterCredits = 0.0;
        double semesterGradePoints = 0.0;

        for (int i = 0; i < numCourses; i++) {
            cout << "\nCourse " << (i + 1) << ":\n";
            Course c;
            cout << "  Enter course name: ";
            cin >> ws;
            getline(cin, c.name);

            c.grade = readGrade("  Enter grade (A/B/C/D/F): ");
            c.creditHours = readPositiveDouble("  Enter credit hours: ");
            c.gradePoints = gradeToPoint(c.grade) * c.creditHours;

            semesterCredits += c.creditHours;
            semesterGradePoints += c.gradePoints;

            courses.push_back(c);
        }

        // Display this semester's course breakdown
        cout << "\n--- Semester " << semesterNumber << " Course Summary ---\n";
        cout << left << setw(20) << "Course" << setw(8) << "Grade"
             << setw(14) << "Credit Hrs" << setw(14) << "Grade Points" << "\n";
        cout << string(56, '-') << "\n";
        for (const auto &c : courses) {
            cout << left << setw(20) << c.name << setw(8) << c.grade
                 << setw(14) << fixed << setprecision(1) << c.creditHours
                 << setw(14) << fixed << setprecision(2) << c.gradePoints << "\n";
        }

        double semesterGPA = (semesterCredits > 0) ? (semesterGradePoints / semesterCredits) : 0.0;
        cout << fixed << setprecision(3);
        cout << "\nSemester " << semesterNumber << " GPA: " << semesterGPA << "\n";

        overallTotalCredits += semesterCredits;
        overallTotalGradePoints += semesterGradePoints;

        double runningCGPA = (overallTotalCredits > 0) ? (overallTotalGradePoints / overallTotalCredits) : 0.0;
        cout << "Overall CGPA so far: " << runningCGPA << "\n";

        cout << "\nAdd another semester? (y/n): ";
        cin >> continueChoice;
        semesterNumber++;

    } while (tolower(continueChoice) == 'y');

    double finalCGPA = (overallTotalCredits > 0) ? (overallTotalGradePoints / overallTotalCredits) : 0.0;

    cout << "\n========================================\n";
    cout << "              FINAL REPORT\n";
    cout << "========================================\n";
    cout << fixed << setprecision(2);
    cout << "Total Credit Hours : " << overallTotalCredits << "\n";
    cout << "Total Grade Points : " << overallTotalGradePoints << "\n";
    cout << fixed << setprecision(3);
    cout << "Final CGPA         : " << finalCGPA << "\n";
    cout << "========================================\n";

    return 0;
}
