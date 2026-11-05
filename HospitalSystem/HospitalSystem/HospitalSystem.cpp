
#include <iostream>
#include <vector>
#include <string>
using namespace std;

//=========================================
// Patient Class
//=========================================

class Patient
{
private:
    string name;
    int age;
    string doctorName;

public:
    Patient(string n, int a)
    {
        name = n;
        age = a;
        doctorName = "Not Assigned";
    }

    string getName()
    {
        return name;
    }

    void assignDoctor(string doctor)
    {
        doctorName = doctor;
    }

    void display()
    {
        cout << "Patient: " << name
            << " | Age: " << age
            << " | Doctor: " << doctorName << endl;
    }
};

//=========================================
// Doctor Class
//=========================================

class Doctor
{
private:
    string name;

public:
    Doctor(string n)
    {
        name = n;
    }

    string getName()
    {
        return name;
    }
};

//=========================================
// Main Function
//=========================================

int main()
{
    vector<Patient> patients;

    int choice;

    do
    {
        cout << "\n=== Hospital System ===\n";
        cout << "1. Add Patient\n";
        cout << "2. Assign Doctor\n";
        cout << "3. Search Patient\n";
        cout << "4. Display All Patients\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        cin.ignore();

        //=========================================
        // Add Patient
        //=========================================

        if (choice == 1)
        {
            string name;
            int age;

            cout << "Enter patient name: ";
            getline(cin, name);

            cout << "Enter age: ";
            cin >> age;
            cin.ignore();

            patients.push_back(Patient(name, age));

            cout << "Patient \"" << name << "\" added.\n";
        }

        //=========================================
        // Assign Doctor
        //=========================================

        else if (choice == 2)
        {
            string patientName;
            string doctorName;
            bool found = false;

            cout << "Enter patient name: ";
            getline(cin, patientName);

            for (int i = 0; i < patients.size(); i++)
            {
                if (patients[i].getName() == patientName)
                {
                    cout << "Enter doctor name: ";
                    getline(cin, doctorName);

                    Doctor doctor(doctorName);
                    patients[i].assignDoctor(doctor.getName());

                    cout << patientName << " assigned to "
                        << doctor.getName() << ".\n";

                    found = true;
                    break;
                }
            }

            if (!found)
            {
                cout << "Patient not found.\n";
            }
        }

        //=========================================
        // Search Patient
        //=========================================

        else if (choice == 3)
        {
            string name;
            bool found = false;

            cout << "Enter patient name: ";
            getline(cin, name);

            for (int i = 0; i < patients.size(); i++)
            {
                if (patients[i].getName() == name)
                {
                    patients[i].display();
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                cout << "Patient not found.\n";
            }
        }

        //=========================================
        // Display All Patients
        //=========================================

        else if (choice == 4)
        {
            if (patients.empty())
            {
                cout << "No patients found.\n";
            }
            else
            {
                for (int i = 0; i < patients.size(); i++)
                {
                    patients[i].display();
                }
            }
        }

        //=========================================
        // Exit
        //=========================================

        else if (choice == 5)
        {
            cout << "Goodbye!\n";
        }

        else
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 5);

    return 0;
}
