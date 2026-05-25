/*
    CGPA CALCULATOR
    Concepts: Arrays, Loops, Functions, Input/Output
*/

#include <iostream>
#include <iomanip>
using namespace std;

// Convert letter grade to grade points
float getGradePoints(string grade) {
    if (grade == "A+" || grade == "A")  return 4.0;
    if (grade == "A-")  return 3.7;
    if (grade == "B+")  return 3.3;
    if (grade == "B")   return 3.0;
    if (grade == "B-")  return 2.7;
    if (grade == "C+")  return 2.3;
    if (grade == "C")   return 2.0;
    if (grade == "C-")  return 1.7;
    if (grade == "D+")  return 1.3;
    if (grade == "D")   return 1.0;
    if (grade == "F")   return 0.0;
    return -1; // invalid
}

int main() {

    cout << "============================\n";
    cout << "      CGPA CALCULATOR       \n";
    cout << "============================\n\n";

    cout << "Grade Scale: A+/A=4.0  A-=3.7  B+=3.3  B=3.0\n";
    cout << "             B-=2.7    C+=2.3  C=2.0   C-=1.7\n";
    cout << "             D+=1.3    D=1.0   F=0.0\n\n";

    int n;
    cout << "Enter number of courses (1-10): ";
    cin >> n;

    while (n < 1 || n > 10) {
        cout << "Please enter between 1 and 10: ";
        cin >> n;
    }

    string grades[10];
    float  credits[10];
    float  gp[10];

    cin.ignore();

    // Input course details
    for (int i = 0; i < n; i++) {
        cout << "\n-- Course " << (i + 1) << " --\n";

        // Grade input with validation
        do {
            cout << "Grade  : ";
            cin >> grades[i];

            // Convert to uppercase
            for (int j = 0; j < grades[i].length(); j++)
                grades[i][j] = toupper(grades[i][j]);

            if (getGradePoints(grades[i]) < 0)
                cout << "Invalid grade! Try again.\n";

        } while (getGradePoints(grades[i]) < 0);

        // Credit hours input with validation
        do {
            cout << "Credits: ";
            cin >> credits[i];

            if (credits[i] <= 0 || credits[i] > 6)
                cout << "Credits must be between 1 and 6.\n";

        } while (credits[i] <= 0 || credits[i] > 6);

        gp[i] = getGradePoints(grades[i]);
    }

    // Calculate GPA
    float totalCredits = 0, totalQP = 0;

    for (int i = 0; i < n; i++) {
        totalCredits += credits[i];
        totalQP      += gp[i] * credits[i];
    }

    float gpa = totalQP / totalCredits;

    // Display summary table
    cout << "\n============================\n";
    cout << "       COURSE SUMMARY       \n";
    cout << "============================\n";
    cout << " No | Grade | Credits |  QP \n";
    cout << "----------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << "  " << (i + 1)
             << "  |  " << left << setw(4) << grades[i]
             << " |   " << fixed << setprecision(1) << credits[i]
             << "   | " << setprecision(2) << gp[i] * credits[i] << "\n";
    }

    // Display result
    cout << "============================\n";
    cout << "Total Credits : " << fixed << setprecision(1) << totalCredits << "\n";
    cout << "Total QP      : " << setprecision(2) << totalQP << "\n";
    cout << "----------------------------\n";
    cout << "GPA           : " << setprecision(2) << gpa << " / 4.00\n";

    // Remark
    cout << "Remark        : ";
    if      (gpa >= 3.7) cout << "Excellent\n";
    else if (gpa >= 3.3) cout << "Very Good\n";
    else if (gpa >= 3.0) cout << "Good\n";
    else if (gpa >= 2.0) cout << "Average\n";
    else if (gpa >= 1.0) cout << "Below Average\n";
    else                 cout << "Failing\n";

    cout << "============================\n";

    return 0;
}
