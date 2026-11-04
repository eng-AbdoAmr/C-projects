
#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

//=========================================
// Student Class
//=========================================

class Student
{
private:
    string id;
    string name;
    vector<string> courses;

public:
    // Constructor
    Student(const string& studentId, const string& studentName)
        : id(studentId), name(studentName)
    {
    }

    //=========================================
    // Getters
    //=========================================

    string getId() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }

    //=========================================
    // Add Course
    //=========================================

    bool addCourse(const string& courseName)
    {
        // Check if the student already has this course
        for (const string& course : courses)
        {
            if (course == courseName)
            {
                return false;
            }
        }

        courses.push_back(courseName);
        return true;
    }

    //=========================================
    // Delete Course
    //=========================================

    bool removeCourse(const string& courseName)
    {
        for (int i = 0; i < courses.size(); i++)
        {
            if (courses[i] == courseName)
            {
                courses.erase(courses.begin() + i);
                return true;
            }
        }

        return false;
    }

    //=========================================
    // Display Student
    //=========================================

    void display() const
    {
        cout << "Student: " << name << " (ID: " << id << ")\n";

        cout << "Courses: ";

        if (courses.empty())
        {
            cout << "No courses enrolled.";
        }
        else
        {
            bool firstCourse = true;

            for (const string& course : courses)
            {
                if (!firstCourse)
                {
                    cout << ", ";
                }

                cout << course;
                firstCourse = false;
            }
        }

        cout << "\n\n";
    }
};


//=========================================
// Find Student by ID or Name
//=========================================

int findStudent(const vector<Student>& students, const string& searchValue)
{
    for (int i = 0; i < students.size(); i++)
    {
        if (students[i].getId() == searchValue ||
            students[i].getName() == searchValue)
        {
            return i;
        }
    }

    return -1;
}


//=========================================
// Add Student
//=========================================

void addStudent(vector<Student>& students)
{
    string id, name;

    cout << "Enter student ID: ";
    getline(cin, id);

    if (findStudent(students, id) != -1)
    {
        cout << "This ID or name is already being used.\n";
        return;
    }

    cout << "Enter student name: ";
    getline(cin, name);

    if (findStudent(students, name) != -1)
    {
        cout << "This ID or name is already being used.\n";
        return;
    }

    Student newStudent(id, name);

    students.push_back(newStudent);

    cout << "Student \"" << name << "\" added successfully.\n";
}


//=========================================
// Delete Student
//=========================================

void deleteStudent(vector<Student>& students)
{
    string searchValue;

    cout << "Enter student ID or name: ";
    getline(cin, searchValue);

    int index = findStudent(students, searchValue);

    if (index == -1)
    {
        cout << "Student not found.\n";
        return;
    }

    cout << "Student \"" << students[index].getName()
        << "\" deleted successfully.\n";

    students.erase(students.begin() + index);
}


//=========================================
// Add Course to Student
//=========================================

void addCourseToStudent(vector<Student>& students)
{
    string searchValue, courseName;

    cout << "Enter student ID or name: ";
    getline(cin, searchValue);

    int index = findStudent(students, searchValue);

    if (index == -1)
    {
        cout << "Student not found.\n";
        return;
    }

    cout << "Enter course name: ";
    getline(cin, courseName);

    if (students[index].addCourse(courseName))
    {
        cout << "Course \"" << courseName << "\" added to "
            << students[index].getName() << ".\n";
    }
    else
    {
        cout << "This student is already enrolled in this course.\n";
    }
}


//=========================================
// Delete Course from Student
//=========================================

void deleteCourseFromStudent(vector<Student>& students)
{
    string searchValue, courseName;

    cout << "Enter student ID or name: ";
    getline(cin, searchValue);

    int index = findStudent(students, searchValue);

    if (index == -1)
    {
        cout << "Student not found.\n";
        return;
    }

    cout << "Enter course name: ";
    getline(cin, courseName);

    if (students[index].removeCourse(courseName))
    {
        cout << "Course \"" << courseName << "\" removed from "
            << students[index].getName() << ".\n";
    }
    else
    {
        cout << "Course not found for this student.\n";
    }
}


//=========================================
// Display All Students
//=========================================

void displayAllStudents(const vector<Student>& students)
{
    if (students.empty())
    {
        cout << "There are no students in the system.\n";
        return;
    }

    cout << "\n=== All Students ===\n";

    for (const Student& student : students)
    {
        student.display();
    }
}


//=========================================
// Main Function
//=========================================

int main()
{
    vector<Student> students;
    int choice;

    do
    {
        cout << "\n=== Student Management System ===\n";
        cout << "1. Add Student\n";
        cout << "2. Delete Student\n";
        cout << "3. Add Course to Student\n";
        cout << "4. Delete Course from Student\n";
        cout << "5. Display All Students\n";
        cout << "6. Exit\n";
        cout << "Choose an option: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input. Please enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            choice = 0;
            continue;
        }

        // Remove the leftover newline before using getline
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
            addStudent(students);
            break;

        case 2:
            deleteStudent(students);
            break;

        case 3:
            addCourseToStudent(students);
            break;

        case 4:
            deleteCourseFromStudent(students);
            break;

        case 5:
            displayAllStudents(students);
            break;

        case 6:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid option. Please choose from 1 to 6.\n";
        }

    } while (choice != 6);

    return 0;
}
