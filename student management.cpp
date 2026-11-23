
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

struct Student
{
    string rollno;
    string name;
    string age;
    string department;
};

void addStudent()
{
    Student s;

    ofstream file("students.txt", ios::app);

    cout << "\nEnter Roll Number: ";
    getline(cin, s.rollno);

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    getline(cin, s.age);

    cout << "Enter Department: ";
    getline(cin, s.department);

    file << s.rollno << "|" << s.name << "|"
         << s.age << "|" << s.department << endl;

    file.close();

    cout << "\nStudent added successfully!\n";
}

void displayStudents()
{
    Student s;
    ifstream file("students.txt");

    if (!file)
    {
        cout << "\nNo student records found!\n";
        return;
    }

    cout << "\n------ STUDENT DETAILS ------\n";

    while (getline(file, s.rollno, '|'))
    {
        getline(file, s.name, '|');
        getline(file, s.age, '|');
        getline(file, s.department);

        cout << "\nRoll Number: " << s.rollno;
        cout << "\nName: " << s.name;
        cout << "\nAge: " << s.age;
        cout << "\nDepartment: " << s.department;
        cout << "\n----------------------------\n";
    }

    file.close();
}

void searchStudent()
{
    Student s;
    string roll;
    bool found = false;

    cout << "\nEnter Roll Number to search: ";
    getline(cin, roll);

    ifstream file("students.txt");

    while (getline(file, s.rollno, '|'))
    {
        getline(file, s.name, '|');
        getline(file, s.age, '|');
        getline(file, s.department);

        if (s.rollno == roll)
        {
            cout << "\nStudent Found!\n";
            cout << "Name: " << s.name << endl;
            cout << "Age: " << s.age << endl;
            cout << "Department: " << s.department << endl;

            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nStudent not found!\n";

    file.close();
}

void updateStudent()
{
    Student s;
    vector<Student> students;
    string roll;
    bool found = false;

    ifstream file("students.txt");

    while (getline(file, s.rollno, '|'))
    {
        getline(file, s.name, '|');
        getline(file, s.age, '|');
        getline(file, s.department);

        students.push_back(s);
    }

    file.close();

    cout << "\nEnter Roll Number to update: ";
    getline(cin, roll);

    for (int i = 0; i < students.size(); i++)
    {
        if (students[i].rollno == roll)
        {
            cout << "Enter New Name: ";
            getline(cin, students[i].name);

            cout << "Enter New Age: ";
            getline(cin, students[i].age);

            cout << "Enter New Department: ";
            getline(cin, students[i].department);

            found = true;
            break;
        }
    }

    if (found)
    {
        ofstream out("students.txt");

        for (int i = 0; i < students.size(); i++)
        {
            out << students[i].rollno << "|"
                << students[i].name << "|"
                << students[i].age << "|"
                << students[i].department << endl;
        }

        out.close();
        cout << "\nStudent updated successfully!\n";
    }
    else
    {
        cout << "\nStudent not found!\n";
    }
}

void deleteStudent()
{
    Student s;
    vector<Student> students;
    string roll;
    bool found = false;

    ifstream file("students.txt");

    while (getline(file, s.rollno, '|'))
    {
        getline(file, s.name, '|');
        getline(file, s.age, '|');
        getline(file, s.department);

        students.push_back(s);
    }

    file.close();

    cout << "\nEnter Roll Number to delete: ";
    getline(cin, roll);

    ofstream out("students.txt");

    for (int i = 0; i < students.size(); i++)
    {
        if (students[i].rollno == roll)
        {
            found = true;
            continue;
        }

        out << students[i].rollno << "|"
            << students[i].name << "|"
            << students[i].age << "|"
            << students[i].department << endl;
    }

    out.close();

    if (found)
        cout << "\nStudent deleted successfully!\n";
    else
        cout << "\nStudent not found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nThank you for using the system!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
