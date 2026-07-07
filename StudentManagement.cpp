#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

struct Student
{
    int id;
    string name;
    int age;
    string course;
    float marks;
};

void addStudent()
{
    Student s;
    ofstream file("students.txt", ios::app);

    cout << "Enter Student ID: ";
    cin >> s.id;
    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;
    cin.ignore();

    cout << "Enter Course: ";
    getline(cin, s.course);

    cout << "Enter Marks: ";
    cin >> s.marks;

    file << s.id << ","
         << s.name << ","
         << s.age << ","
         << s.course << ","
         << s.marks << endl;

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents()
{
    ifstream file("students.txt");
    string line;

    cout << "\n----- Student Records -----\n";

    while(getline(file, line))
    {
        stringstream ss(line);

        string id, name, age, course, marks;

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, age, ',');
        getline(ss, course, ',');
        getline(ss, marks, ',');

        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Course: " << course << endl;
        cout << "Marks: " << marks << endl;
        cout << "--------------------------\n";
    }

    file.close();
}

void searchStudent()
{
    ifstream file("students.txt");
    string line;
    int searchId;
    bool found = false;

    cout << "Enter Student ID to Search: ";
    cin >> searchId;

    while(getline(file, line))
    {
        stringstream ss(line);

        string id, name, age, course, marks;

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, age, ',');
        getline(ss, course, ',');
        getline(ss, marks, ',');

        if(stoi(id) == searchId)
        {
            cout << "\nStudent Found!\n";
            cout << "ID: " << id << endl;
            cout << "Name: " << name << endl;
            cout << "Age: " << age << endl;
            cout << "Course: " << course << endl;
            cout << "Marks: " << marks << endl;
            found = true;
            break;
        }
    }

    if(!found)
        cout << "Student Not Found!\n";

    file.close();
}

void updateStudent()
{
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    string line;
    int searchId;
    bool found = false;

    cout << "Enter Student ID to Update: ";
    cin >> searchId;
    cin.ignore();

    while(getline(file, line))
    {
        stringstream ss(line);

        Student s;
        string sid;

        getline(ss, sid, ',');
        s.id = stoi(sid);

        getline(ss, s.name, ',');
        ss >> s.age;
        ss.ignore();

        getline(ss, s.course, ',');
        ss >> s.marks;

        if(s.id == searchId)
        {
            found = true;

            cout << "Enter New Name: ";
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;
            cin.ignore();

            cout << "Enter New Course: ";
            getline(cin, s.course);

            cout << "Enter New Marks: ";
            cin >> s.marks;
            cin.ignore();
        }

        temp << s.id << ","
             << s.name << ","
             << s.age << ","
             << s.course << ","
             << s.marks << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found)
        cout << "Student Updated Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

void deleteStudent()
{
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    string line;
    int searchId;
    bool found = false;

    cout << "Enter Student ID to Delete: ";
    cin >> searchId;

    while(getline(file, line))
    {
        stringstream ss(line);

        string sid;
        getline(ss, sid, ',');

        if(stoi(sid) != searchId)
            temp << line << endl;
        else
            found = true;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found)
        cout << "Student Deleted Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << "     STUDENT MANAGEMENT SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch(choice)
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
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}