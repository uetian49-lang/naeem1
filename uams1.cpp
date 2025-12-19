#include <iostream>
#include <fstream>
#include <conio.h>
using namespace std;

const int MAX = 100; 

string nameArr[MAX];
string regArr[MAX];
string cnicArr[MAX];
int matricArr[MAX];
int fscArr[MAX];

int studentCount = 0;

bool login();
int menu();
void addStudent();
void viewStudents();
void updateStudent(); 
void deleteStudent();
void searchStudent();
void loadFromFile();
void saveToFile();

int main()
{
    loadFromFile();   
    if (!login())
    {
        cout << "Access Denied!" << endl;
        return 0;
    }
    while (true)
    {
        system("cls");
        int choice = menu();
        switch (choice)
        {
        case 1:
            addStudent();
            break;
        case 2:
            viewStudents();
            break;
        case 3:
            updateStudent();
            break;
        case 4:
            deleteStudent();
            break;
        case 5:
            searchStudent();
            break;
        case 6:
            saveToFile();
            cout << "Exiting program..." << endl;
            return 0;
        default:
            cout << "Invalid choice!" << endl;
            getch();
        }
    }
}
void loadFromFile()
{
    ifstream file("uams1txt.txt");
    if (!file)
        return;
    studentCount = 0;
    while (!file.eof())
    {
        getline(file, nameArr[studentCount]);
        if (nameArr[studentCount] == "" || file.eof())
            break;
        getline(file,regArr[studentCount]);
        getline(file,cnicArr[studentCount]);
        file>>matricArr[studentCount];
        file>>fscArr[studentCount];
        file.ignore();
        studentCount++;
    }
    file.close();
}
void saveToFile()
{
    ofstream file("uams1txt.txt");
    for (int i = 0; i < studentCount; i++)
    {
        file<<nameArr[i] << endl;
        file<<regArr[i] << endl;
        file<<cnicArr[i] << endl;
        file<<matricArr[i] << endl;
        file<<fscArr[i] << endl;
    }
    file.close();
}
bool login()
{
    string username, password;
    cout<<"==== LOGIN SYSTEM ====" << endl;
    cout<<"Username: ";
    cin>>username;
    cout<<"Password: ";
    cin>>password;
    if (username == "Naeem" && password == "5656")
    {
        cout << "Login Successful!" << endl;
        getch();
        return true;
    }
    cout << "Invalid login credentials!" << endl;
    getch();
    return false;
}
int menu()
{
    int a;
    cout<<"                                                                                                                               " << endl;
    cout<<" ~~~~~             ~~~~~                ~~~~~~~~~~                  ~~~~~~~~                 ~~~~~~~~         ~~~~~~~~~     " << endl;
    cout<<" ~~~~~             ~~~~~               ~~~~~~~~~~~~                 ~~~~ ~~~~               ~~~~ ~~~~      ~~~~      ~~~~   " << endl;
    cout<<" ~~~~~             ~~~~~              ~~~~      ~~~~                ~~~~  ~~~~             ~~~~  ~~~~     ~~~~        ~~~~ " << endl;
    cout<<" ~~~~~             ~~~~~            ~~~~          ~~~~              ~~~~    ~~~~         ~~~~    ~~~~      ~~~~                " << endl;
    cout<<" ~~~~~             ~~~~~          ~~~~              ~~~~            ~~~~      ~~~~     ~~~~      ~~~~       ~~~~               " << endl;
    cout<<" ~~~~~             ~~~~~         ~~~~~~~~~~~~~~~~~~~~~~~~           ~~~~       ~~~~~~~~~~~       ~~~~         ~~~~             " << endl;
    cout<<" ~~~~~             ~~~~~        ~~~~~~~~~~~~~~~~~~~~~~~~~~          ~~~~         ~~~~~~~~        ~~~~           ~~~~           " << endl;
    cout<<" ~~~~~             ~~~~~       ~~~~~~~~~~~~~~~~~~~~~~~~~~~          ~~~~          ~~~~~~         ~~~~              ~~~~        " << endl;
    cout<<" ~~~~~             ~~~~~      ~~~~                      ~~~~        ~~~~                         ~~~~                ~~~~      " << endl;
    cout<<" ~~~~~             ~~~~~     ~~~~                        ~~~~       ~~~~                         ~~~~                 ~~~~    " << endl;
    cout<<"  ~~~~~           ~~~~~     ~~~~                          ~~~~      ~~~~                         ~~~~                 ~~~~  " << endl;
    cout<<"   ~~~~~         ~~~~~     ~~~~                            ~~~~     ~~~~                         ~~~~   ~~~~          ~~~~ " << endl;
    cout<<"    ~~~~~       ~~~~~     ~~~~                              ~~~~    ~~~~                         ~~~~    ~~~~         ~~~~ " << endl;
    cout<<"      ~~~~~~~~~~~~~      ~~~~                                ~~~~   ~~~~                         ~~~~      ~~~~     ~~~~   " << endl;
    cout<<"          ~~~~~~        ~~~~                                  ~~~~  ~~~~                         ~~~~         ~~~~~~~~     " << endl;
    cout<<"                                                                                                                               " << endl;
    cout<<"==============================" << endl;
    cout<<"      WELCOME TO UAMS         " << endl;
    cout<<"==============================" << endl;   
    cout<<"1. Add Student" << endl;
    cout<<"2. View Students" << endl;
    cout<<"3. Update Student" << endl;
    cout<<"4. Delete Student" << endl;
    cout<<"5. Search Student" << endl;
    cout<<"6. Exit" << endl;
    cout<<"Enter choice: ";
    cin>>a;
    return a;
}
void addStudent()
{
    if (studentCount >= MAX)
    {
        cout<<"Maximum student limit reached!"<<endl;
        getch();
        return;
    }
    cin.ignore();
    cout<<"====== ADD STUDENT ======" << endl;
    cout<<"Enter Name: ";
    getline(cin, nameArr[studentCount]);
    cout<<"Enter Registration Number: ";
    getline(cin, regArr[studentCount]);
    cout<<"Enter CNIC: ";
    getline(cin, cnicArr[studentCount]);
    cout<<"Enter Matric Marks: ";
    cin>>matricArr[studentCount];
    cout<<"Enter FSC Marks: ";
    cin>>fscArr[studentCount];
    studentCount++;
    saveToFile();
    cout<<"Student added successfully!" << endl;
    getch();
}

void viewStudents()
{
    cout << "========== VIEW STUDENTS ==========" << endl;
    if (studentCount == 0)
    {
        cout << "No student data available!" << endl;
        getch();
        return;
    }
    for (int i = 0; i < studentCount; i++)
    {
        cout<<"\n--- Student " << i + 1 << " ---\n";
        cout<<"Name: " << nameArr[i] << endl;
        cout<<"Registration No: " << regArr[i] << endl;
        cout<<"CNIC: " << cnicArr[i] << endl;
        cout<<"Matric Marks: " << matricArr[i] << endl;
        cout<<"FSC Marks: " << fscArr[i] << endl;
    }
    getch();
}

void updateStudent()
{
    cin.ignore();
    string reg;
    cout << "Enter Registration Number to update: ";
    getline(cin, reg);
    for (int i = 0; i < studentCount; i++)
    {
        if (regArr[i] == reg)
        {
            cout << "====== UPDATE STUDENT ======" << endl;
            cout << "Enter New Name: ";
            getline(cin, nameArr[i]);
            cout << "Enter New Registration Number: ";
            getline(cin, regArr[i]);
            cout << "Enter New CNIC: ";
            getline(cin, cnicArr[i]);
            cout << "Enter New Matric Marks: ";
            cin >> matricArr[i];
            cout << "Enter New FSC Marks: ";
            cin >> fscArr[i];
            saveToFile();
            cout << "Updated Successfully!" << endl;
            getch();
            return;
        }
    }
    cout << "Student Not Found!" << endl;
    getch();
}

void deleteStudent()
{
    cin.ignore();
    string reg;
    cout << "Enter Registration Number to delete: ";
    getline(cin, reg);
    for (int i = 0; i < studentCount; i++)
    {
        if (regArr[i] == reg)
        {
            for (int j = i; j < studentCount - 1; j++)
            {
                nameArr[j] = nameArr[j + 1];
                regArr[j] = regArr[j + 1];
                cnicArr[j] = cnicArr[j + 1];
                matricArr[j] = matricArr[j + 1];
                fscArr[j] = fscArr[j + 1];
            }
            studentCount--;
            saveToFile();
            cout << "Deleted Successfully!" << endl;
            getch();
            return;
        }
    }
    cout << "Student Not Found!" << endl;
    getch();
}

void searchStudent()
{
    cin.ignore();
    string reg;
    cout << "Enter Registration Number to search: ";
    getline(cin, reg);
    for (int i = 0; i < studentCount; i++)
    {
        if (regArr[i] == reg)
        {
            cout<<"====== STUDENT FOUND ======" << endl;
            cout<<"Name: " << nameArr[i] << endl;
            cout<<"CNIC: " << cnicArr[i] << endl;
            cout<<"Matric: " << matricArr[i] << endl;
            cout<<"FSC: " << fscArr[i] << endl;
            getch();
            return;
        }
    }
    cout << "Student Not Found!" << endl;
    getch();
}
