#include <iostream>
#include <string>

using namespace std;

struct student{
    string name;
    int studentID;
    int units; // تعداد واحد اخذ شده
    float gpa;
    string securityCode;
    student * next;
};

void addStudent(student*& head, const string & name, int studentID, int units, float gpa, const string & securityCode){
    student* newstudent = new student;
    newstudent->name = name;
    newstudent->studentID = studentID;
    newstudent->units = units;
    newstudent->gpa = gpa;
    newstudent->securityCode = securityCode;
        if (head == nullptr) {
        head = newstudent;
        return;
    }


    student* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newstudent;
}


bool deletestudent(student*& head, int studentID){
    if (head == nullptr) return false;

    if (head->studentID == studentID) {
        student* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    student* prev = head;
    student* curr = head->next;

    while (curr != nullptr) {
        if (curr->studentID == studentID) {
            prev->next = curr->next;
            delete curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    return false;
}


student* searchStudent(student* & head, int studentID){
    student* temp = head;
    while (temp != nullptr) {
        if (temp->studentID == studentID)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}

bool updatestudent(student*& head, int studentID, int newunits, float newgpa){
    student* st = searchStudent(head, studentID);
    if (st == nullptr) return false;

    st->units = newunits;
    st->gpa = newgpa;
    return true;
}

void displayAllRecords(student* head){
    if (head == nullptr) {
        cout << "there is nothing to display.\n" << endl;
        return;
    }

    student* temp = head;
    while (temp != nullptr) {
        cout << "Name: " << temp->name
             << ", studentID : " << temp->studentID
             << ", units : " << temp->units
             << ", gpa : " << temp->gpa
             << ", security code : " << temp->securityCode
             << endl;
        temp = temp->next;
    }
}

int main(){
    student* head = nullptr; 
    bool end = false;
    cout << "welcome to this mini project\n";
    
    while (true){
        int n {};
        cout << "\noptions:\n1.add a new student\n2.delete a student\n3.searching by student ID\n";
        cout << "4.updating the gpa\n5.show all data\n6.exit\n";
        cout << "enter the number of action that you want to do : ";
        cin >> n;
        string name;
        int studentID;
        int units; 
        float gpa;
        string securityCode;

        switch (n){
        case 1:
            cout << "enter the name : ";
            cin >> name;
            cout << "enter the student id : ";
            cin >> studentID;
            cout << "enter the units : ";
            cin >> units;
            cout << "enter the gpa : ";
            cin >> gpa;
            cout << "enter the security code : ";
            cin >> securityCode;
            addStudent(head, name, studentID, units, gpa, securityCode); // اصلاح: استفاده از head
            cout << "registered successfully\n";
            break;

        case 2:
            cout << "enter student ID to delete: ";
            cin >> studentID;
            if (deletestudent(head, studentID)) {
                cout << "student deleted successfully\n";
            } else {
                cout << "student not found\n";
            }
            break;

        case 3:
            cout << "enter student ID to search: ";
            cin >> studentID;
            {
                student* found = searchStudent(head, studentID);
                if (found != nullptr) {
                    cout << "student found:\n";
                    cout << "Name: " << found->name
                         << ", ID: " << found->studentID
                         << ", Units: " << found->units
                         << ", GPA: " << found->gpa << endl;
                } else {
                    cout << "student not found\n";
                }
            }
            break;

        case 4:
            cout << "enter student ID: ";
            cin >> studentID;
            cout << "enter new units: ";
            cin >> units;
            cout << "enter new gpa: ";
            cin >> gpa;
            if (updatestudent(head, studentID, units, gpa)) {
                cout << "student updated successfully\n";
            } else {
                cout << "student not found\n";
            }
            break;

        case 5:
            displayAllRecords(head);
            break;

        case 6:
            end = true;
            break;
        
        default:
            cout << "invalid option! please try again.\n";
            break;
        }
        if (end) break;
    }

    student* current = head;
    while (current != nullptr) {
        student* next = current->next;
        delete current;
        current = next;
    }
    
    return 0;
}
