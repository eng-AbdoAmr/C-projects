
#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
using namespace std;

//=========================================
// Subject Grade Structure
//=========================================

struct SubjectGrade
{
    string subject;
    double grade;
};

//=========================================
// Student Class
//=========================================

class Student
{
private:
    int id;
    string name;
    vector<SubjectGrade> grades;

public:

    // Constructor
    Student(int id, string name)
    {
        this->id = id;
        this->name = name;
    }

    // Getters
    int getID() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }

    // Add Grade
            bool addGrade(string subject, double grade)
            {
                for (int i = 0; i < grades.size(); i++)
                {
                    if (grades[i].subject == subject)
                        return false;
                }

                grades.push_back({ subject, grade });
                return true;
            }

    // Calculate Average
    double getAverage() const
    {
        if (grades.empty())
            return 0;

        double total = 0;

        for (int i = 0; i < grades.size(); i++)
        {
            total += grades[i].grade;
        }

        return total / grades.size();
    }

    // Calculate Letter Grade
    char getLetterGrade() const
    {
        double average = getAverage();

        if (average >= 85)
            return 'A';
        else if (average >= 75)
            return 'B';
        else if (average >= 65)
            return 'C';
        else if (average >= 50)
            return 'D';
        else
            return 'F';
    }

    // Display Student Report
    void displayReport() const
    {
        cout << "\nStudent: " << name << endl;
        cout << "ID: " << id << endl;

        if (grades.empty())
        {
            cout << "No grades recorded yet.\n";
            return;
        }

        for (int i = 0; i < grades.size(); i++)
        {
            cout << grades[i].subject << ": "
                << grades[i].grade << endl;
        }

        cout << fixed << setprecision(1);

        cout << "Average: " << getAverage()
            << " | Grade: " << getLetterGrade() << endl;
    }

    bool hasGrades() const
    {
        return !grades.empty();
    }
};

//=========================================
// Student Management System Class
//=========================================

class StudentManagementSystem
{
private:
    vector<Student> students;
    int nextID;

    // Find Student
    int findStudentIndex(string name)
    {
        for (int i = 0; i < students.size(); i++)
        {
            if (students[i].getName() == name)
                return i;
        }

        return -1;
    }

    // Add Student
    void addStudent()
    {
        string name;

        cout << "Enter student name: ";
        getline(cin, name);

        if (findStudentIndex(name) != -1)
        {
            cout << "Student already exists.\n";
            return;
        }

        students.push_back(Student(nextID, name));

        cout << "Student \"" << name << "\" added.\n";

        nextID++;
    }

    // Record Grade
    void recordGrade()
    {
        string name;
        string subject;
        double grade;

        cout << "Enter student name: ";
        getline(cin, name);

        int index = findStudentIndex(name);

        if (index == -1)
        {
            cout << "Student not found.\n";
            return;
        }

        cout << "Enter subject: ";
        getline(cin, subject);

        cout << "Enter grade: ";
        cin >> grade;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (grade < 0 || grade > 100)
        {
            cout << "Error: Grade must be between 0 and 100.\n";
            return;
        }

        if (students[index].addGrade(subject, grade))
            cout << "Grade recorded.\n";
        else
            cout << "Grade for this subject already exists.\n";
    }

    // Display Report
    void displayReport()
    {
        if (students.empty())
        {
            cout << "No students registered.\n";
            return;
        }

        double totalClassAverage = 0;
        int studentsWithGrades = 0;

        cout << fixed << setprecision(1);

        cout << "\n========== Student Reports ==========\n";

        for (int i = 0; i < students.size(); i++)
        {
            students[i].displayReport();

            if (students[i].hasGrades())
            {
                totalClassAverage += students[i].getAverage();
                studentsWithGrades++;
            }
        }

        cout << "\n========== Class Report ==========\n";

        cout << "Total Students: " << students.size() << endl;

        if (studentsWithGrades > 0)
        {
            cout << "Class Average: "
                << totalClassAverage / studentsWithGrades << endl;
        }
        else
        {
            cout << "No grades recorded yet.\n";
        }
    }

public:

    // Constructor
    StudentManagementSystem()
    {
        nextID = 1;
    }

    // Run System
    void run()
    {
        int choice;

        do
        {
            cout << "\n=== Student Grades System ===\n";
            cout << "1. Add Student\n";
            cout << "2. Record Grade\n";
            cout << "3. Display Report\n";
            cout << "4. Exit\n";
            cout << "Choose an option: ";

            if (!(cin >> choice))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input.\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice)
            {
            case 1:
                addStudent();
                break;

            case 2:
                recordGrade();
                break;

            case 3:
                displayReport();
                break;

            case 4:
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice.\n";
            }

        } while (choice != 4);
    }
};

//=========================================
// Main Function
//=========================================

int main()
{
    StudentManagementSystem system;

    system.run();

}
