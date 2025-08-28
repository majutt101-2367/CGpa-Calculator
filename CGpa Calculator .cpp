#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Course {
private:
    string grade;
    int creditHours;
    double gradePoint;

public:
    Course() {
        grade = "";
        creditHours = 0;
        gradePoint = 0.0;
    }

    void inputCourse() {
        cout << "Enter Grade (A, B+, B, C+, C, F): ";
        cin >> grade;
        cout << "Enter Credit Hours: ";
        cin >> creditHours;

        if (grade == "A" || grade == "a") gradePoint = 4.0;
        else if (grade == "B+" || grade == "b+") gradePoint = 3.5;
        else if (grade == "B" || grade == "b") gradePoint = 3.0;
        else if (grade == "C+" || grade == "c+") gradePoint = 2.5;
        else if (grade == "C" || grade == "c") gradePoint = 2.0;
        else gradePoint = 0.0; // F
    }

    double getGradePoints() {
        return gradePoint * creditHours;
    }

    int getCreditHours() {
        return creditHours;
    }

    string getGrade() {
        return grade;
    }
};

class Semester {
private:
    int numCourses;
    Course* courses;
    double semesterGPA;
    int totalCredits;
    double totalGradePoints;

public:
    Semester() {
        numCourses = 0;
        courses = nullptr;
        semesterGPA = 0.0;
        totalCredits = 0;
        totalGradePoints = 0.0;
    }

    void inputSemester(int semNo) {
        cout << "\n=== Semester " << semNo << " ===\n";
        cout << "Enter number of courses: ";
        cin >> numCourses;

        courses = new Course[numCourses];

        for (int i = 0; i < numCourses; i++) {
            cout << "\nCourse " << i + 1 << " details:\n";
            courses[i].inputCourse();
            totalGradePoints += courses[i].getGradePoints();
            totalCredits += courses[i].getCreditHours();
        }

        semesterGPA = (totalCredits > 0) ? totalGradePoints / totalCredits : 0;
    }

    void displaySemester(int semNo) {
        cout << fixed << setprecision(2);
        cout << "\n--- Semester " << semNo << " Result ---\n";
        for (int i = 0; i < numCourses; i++) {
            cout << "Course " << i + 1 << ": Grade = "
                 << courses[i].getGrade()
                 << ", Credit Hours = "
                 << courses[i].getCreditHours() << endl;
        }
        cout << "Semester GPA: " << semesterGPA << endl;
    }

    double getTotalGradePoints() {
        return totalGradePoints;
    }

    int getTotalCredits() {
        return totalCredits;
    }

    ~Semester() {
        delete[] courses;
    }
};

class CGPACalculator {
private:
    int totalSemesters;
    double overallGradePoints;
    int overallCredits;

public:
    CGPACalculator() {
        totalSemesters = 0;
        overallGradePoints = 0;
        overallCredits = 0;
    }

    void calculate() {
        cout << "Enter number of semesters: ";
        cin >> totalSemesters;

        Semester* semesters = new Semester[totalSemesters];

        for (int i = 0; i < totalSemesters; i++) {
            semesters[i].inputSemester(i + 1);
            semesters[i].displaySemester(i + 1);

            overallGradePoints += semesters[i].getTotalGradePoints();
            overallCredits += semesters[i].getTotalCredits();
        }

        double cgpa = (overallCredits > 0) ? overallGradePoints / overallCredits : 0;

        cout << fixed << setprecision(2);
        cout << "\n====================================\n";
        cout << "Final CGPA after " << totalSemesters << " semesters: " << cgpa << endl;
        cout << "====================================\n";

        delete[] semesters;
    }
};

int main() {
    CGPACalculator calc;
    calc.calculate();
    return 0;
}


