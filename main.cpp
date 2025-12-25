#include <iostream>
#include <string>
#include <memory>
#include <stdexcept>
#include <iomanip>
#include <limits>

using namespace std;

// custom exception classes
class StudentException : public exception {
private:
    string message;
public:
    explicit StudentException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class LinkedListException : public exception {
private:
    string message;
public:
    explicit LinkedListException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// input validation utilities
class InputValidator {
public:
    static double getValidGPA(const string& prompt) {
        double value;
        while (true) {
            cout << prompt;
            cin >> value;
            if (cin.fail() || value < 0.0 || value > 20.0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "error: gpa must be between 0.0 and 20.0. please try again.\n";
            } else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
    }

    static string getValidName(const string& prompt) {
        string name;
        while (true) {
            cout << prompt;
            getline(cin, name);
            
            if (name.empty()) {
                cout << "error: name cannot be empty. please try again.\n";
                continue;
            }
            
            bool valid = true;
            for (char c : name) {
                if (!isalpha(c) && c != ' ' && c != '-') {
                    valid = false;
                    break;
                }
            }
            
            if (!valid) {
                cout << "error: name can only contain letters, spaces, and hyphens. please try again.\n";
            } else {
                return name;
            }
        }
    }

    static string getValidStudentID(const string& prompt) {
        string id;
        while (true) {
            cout << prompt;
            getline(cin, id);
            
            if (id.empty()) {
                cout << "error: student id cannot be empty. please try again.\n";
                continue;
            }
            
            bool valid = true;
            for (char c : id) {
                if (!isdigit(c)) {
                    valid = false;
                    break;
                }
            }
            
            if (!valid) {
                cout << "error: student id must contain only digits. please try again.\n";
            } else {
                return id;
            }
        }
    }

    static int getValidInt(const string& prompt, int min, int max) {
        int value;
        while (true) {
            cout << prompt;
            cin >> value;
            if (cin.fail() || value < min || value > max) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "error: please enter a number between " << min << " and " << max << ".\n";
            } else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
    }
};

// student class
class Student {
private:
    string firstName;
    string lastName;
    string studentID;
    double overallGPA;
    double semester1GPA;
    double semester2GPA;

public:
    // constructor
    Student(const string& first, const string& last, const string& id,
            double overall, double sem1, double sem2) 
        : firstName(first), lastName(last), studentID(id), 
          overallGPA(overall), semester1GPA(sem1), semester2GPA(sem2) {}

    // getters
    string getFirstName() const { return firstName; }
    string getLastName() const { return lastName; }
    string getStudentID() const { return studentID; }
    double getOverallGPA() const { return overallGPA; }
    double getSemester1GPA() const { return semester1GPA; }
    double getSemester2GPA() const { return semester2GPA; }

    // check conditions
    bool hasAllAGrades() const {
        return overallGPA >= 17.0 && semester1GPA >= 17.0 && semester2GPA >= 17.0;
    }

    bool hasOnlyOverallA() const {
        return overallGPA >= 17.0 && (semester1GPA < 17.0 || semester2GPA < 17.0);
    }

    bool hasConditionalSemester() const {
        return semester1GPA < 12.0 || semester2GPA < 12.0;
    }

    // overload output operator
    friend ostream& operator<<(ostream& os, const Student& student) {
        os << fixed << setprecision(2);
        os << "Student ID: " << student.studentID << "\n";
        os << "Name: " << student.firstName << " " << student.lastName << "\n";
        os << "Overall GPA: " << student.overallGPA << "\n";
        os << "Semester 1 GPA: " << student.semester1GPA << "\n";
        os << "Semester 2 GPA: " << student.semester2GPA << "\n";
        os << "Status: ";
        if (student.hasAllAGrades()) os << "All A Grades";
        else if (student.hasOnlyOverallA()) os << "Only Overall A";
        else if (student.hasConditionalSemester()) os << "Conditional Semester";
        else os << "Regular";
        os << "\n" << string(40, '-') << "\n";
        return os;
    }
};

// node class for doubly linked list
template<typename T>
class Node {
public:
    T data;
    shared_ptr<Node<T>> next;
    shared_ptr<Node<T>> prev;

    Node(const T& value) : data(value), next(nullptr), prev(nullptr) {}
};

// doubly linked list class
template<typename T>
class DoublyLinkedList {
private:
    shared_ptr<Node<T>> head;
    shared_ptr<Node<T>> tail;
    size_t size;

    shared_ptr<Node<T>> findNodeByID(const string& studentID) const {
        auto current = head;
        while (current != nullptr) {
            if (current->data.getStudentID() == studentID) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    // destructor
    ~DoublyLinkedList() {
        clear();
    }

    void clear() {
        while (head != nullptr) {
            auto temp = head;
            head = head->next;
            temp->next = nullptr;
            temp->prev = nullptr;
        }
        tail = nullptr;
        size = 0;
    }

    // insertion methods
    void insertAtFront(const T& value) {
        if (studentIDExists(value.getStudentID())) {
            throw LinkedListException("Student with ID " + value.getStudentID() + " already exists");
        }

        auto newNode = make_shared<Node<T>>(value);
        
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        size++;
    }

    void insertAtEnd(const T& value) {
        if (studentIDExists(value.getStudentID())) {
            throw LinkedListException("Student with ID " + value.getStudentID() + " already exists");
        }

        auto newNode = make_shared<Node<T>>(value);
        
        if (tail == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        size++;
    }

    void insertAfter(const string& targetStudentID, const T& value) {
        if (studentIDExists(value.getStudentID())) {
            throw LinkedListException("Student with ID " + value.getStudentID() + " already exists");
        }

        auto targetNode = findNodeByID(targetStudentID);
        if (targetNode == nullptr) {
            throw LinkedListException("Student with ID " + targetStudentID + " not found");
        }

        if (targetNode == tail) {
            insertAtEnd(value);
            return;
        }

        auto newNode = make_shared<Node<T>>(value);
        newNode->next = targetNode->next;
        newNode->prev = targetNode;
        targetNode->next->prev = newNode;
        targetNode->next = newNode;
        size++;
    }

    // deletion methods
    void deleteFromFront() {
        if (head == nullptr) {
            throw LinkedListException("Cannot delete from empty list");
        }

        if (head == tail) {
            head = tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }
        size--;
    }

    void deleteFromEnd() {
        if (tail == nullptr) {
            throw LinkedListException("Cannot delete from empty list");
        }

        if (head == tail) {
            head = tail = nullptr;
        } else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        size--;
    }

    void deleteAfter(const string& targetStudentID) {
        auto targetNode = findNodeByID(targetStudentID);
        if (targetNode == nullptr) {
            throw LinkedListException("Student with ID " + targetStudentID + " not found");
        }

        if (targetNode == tail) {
            throw LinkedListException("No node after the tail to delete");
        }

        if (targetNode->next == tail) {
            deleteFromEnd();
        } else {
            auto nodeToDelete = targetNode->next;
            targetNode->next = nodeToDelete->next;
            nodeToDelete->next->prev = targetNode;
            size--;
        }
    }

    // display methods
    void displayAll() const {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        auto current = head;
        cout << "\n=== ALL STUDENTS ===\n";
        while (current != nullptr) {
            cout << current->data;
            current = current->next;
        }
    }

    void displayAllAGrades() const {
        auto current = head;
        bool found = false;
        
        cout << "\n=== STUDENTS WITH ALL A GRADES ===\n";
        while (current != nullptr) {
            if (current->data.hasAllAGrades()) {
                cout << current->data;
                found = true;
            }
            current = current->next;
        }
        
        if (!found) {
            cout << "No students with all A grades found.\n";
        }
    }

    void displayOnlyOverallA() const {
        auto current = head;
        bool found = false;
        
        cout << "\n=== STUDENTS WITH ONLY OVERALL A GRADE ===\n";
        while (current != nullptr) {
            if (current->data.hasOnlyOverallA()) {
                cout << current->data;
                found = true;
            }
            current = current->next;
        }
        
        if (!found) {
            cout << "No students with only overall A grade found.\n";
        }
    }

    void displayConditionalStudents() const {
        auto current = head;
        bool found = false;
        
        cout << "\n=== STUDENTS WITH CONDITIONAL SEMESTERS ===\n";
        while (current != nullptr) {
            if (current->data.hasConditionalSemester()) {
                cout << current->data;
                found = true;
            }
            current = current->next;
        }
        
        if (!found) {
            cout << "No students with conditional semesters found.\n";
        }
    }

    // utility methods
    size_t getSize() const { return size; }
    bool isEmpty() const { return size == 0; }

    // check if student id exists
    bool studentIDExists(const string& studentID) const {
        return findNodeByID(studentID) != nullptr;
    }
};

// user interface class
class StudentManagementSystem {
private:
    DoublyLinkedList<Student> studentList;

    void displayMenu() {
        cout << "\n=== STUDENT MANAGEMENT SYSTEM ===\n";
        cout << "1. Add Student at Front\n";
        cout << "2. Add Student at End\n";
        cout << "3. Add Student After Specific Student\n";
        cout << "4. Delete Student from Front\n";
        cout << "5. Delete Student from End\n";
        cout << "6. Delete Student After Specific Student\n";
        cout << "7. Display All Students\n";
        cout << "8. Display Students with All A Grades\n";
        cout << "9. Display Students with Only Overall A Grade\n";
        cout << "10. Display Students with Conditional Semesters\n";
        cout << "11. Display Statistics\n";
        cout << "0. Exit\n";
    }

    Student getStudentInfoFromUser() {
        cout << "\n--- Enter Student Information ---\n";
        string firstName = InputValidator::getValidName("First Name: ");
        string lastName = InputValidator::getValidName("Last Name: ");
        string studentID = InputValidator::getValidStudentID("Student ID: ");
        double overallGPA = InputValidator::getValidGPA("Overall GPA (0-20): ");
        double sem1GPA = InputValidator::getValidGPA("Semester 1 GPA (0-20): ");
        double sem2GPA = InputValidator::getValidGPA("Semester 2 GPA (0-20): ");

        return Student(firstName, lastName, studentID, overallGPA, sem1GPA, sem2GPA);
    }

    void handleAddStudentAtFront() {
        try {
            Student student = getStudentInfoFromUser();
            studentList.insertAtFront(student);
            cout << "SUCCESS: Student added at front.\n";
        } catch (const exception& e) {
            cout << "ERROR: " << e.what() << "\n";
        }
    }

    void handleAddStudentAtEnd() {
        try {
            Student student = getStudentInfoFromUser();
            studentList.insertAtEnd(student);
            cout << "SUCCESS: Student added at end.\n";
        } catch (const exception& e) {
            cout << "ERROR: " << e.what() << "\n";
        }
    }

    void handleAddStudentAfter() {
        try {
            if (studentList.isEmpty()) {
                cout << "ERROR: List is empty. Cannot add after specific student.\n";
                return;
            }

            string targetID = InputValidator::getValidStudentID("Enter target student ID: ");
            
            if (!studentList.studentIDExists(targetID)) {
                cout << "ERROR: Student with ID " << targetID << " not found.\n";
                return;
            }

            Student student = getStudentInfoFromUser();
            studentList.insertAfter(targetID, student);
            cout << "SUCCESS: Student added after student ID " << targetID << ".\n";
        } catch (const exception& e) {
            cout << "ERROR: " << e.what() << "\n";
        }
    }

    void handleDeleteFromFront() {
        try {
            if (studentList.isEmpty()) {
                cout << "ERROR: List is empty. Nothing to delete.\n";
                return;
            }
            studentList.deleteFromFront();
            cout << "SUCCESS: Student deleted from front.\n";
        } catch (const exception& e) {
            cout << "ERROR: " << e.what() << "\n";
        }
    }

    void handleDeleteFromEnd() {
        try {
            if (studentList.isEmpty()) {
                cout << "ERROR: List is empty. Nothing to delete.\n";
                return;
            }
            studentList.deleteFromEnd();
            cout << "SUCCESS: Student deleted from end.\n";
        } catch (const exception& e) {
            cout << "ERROR: " << e.what() << "\n";
        }
    }

    void handleDeleteAfter() {
        try {
            if (studentList.isEmpty()) {
                cout << "ERROR: List is empty. Cannot delete after specific student.\n";
                return;
            }

            string targetID = InputValidator::getValidStudentID("Enter target student ID: ");
            
            if (!studentList.studentIDExists(targetID)) {
                cout << "ERROR: Student with ID " << targetID << " not found.\n";
                return;
            }

            studentList.deleteAfter(targetID);
            cout << "SUCCESS: Student deleted after student ID " << targetID << ".\n";
        } catch (const exception& e) {
            cout << "ERROR: " << e.what() << "\n";
        }
    }

    void displayStatistics() {
        cout << "\n=== SYSTEM STATISTICS ===\n";
        cout << "Total students: " << studentList.getSize() << "\n";
        cout << "List status: " << (studentList.isEmpty() ? "Empty" : "Not empty") << "\n";
    }

    void clearScreen() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

public:
    void run() {
        int choice;
        
        do {
            clearScreen();
            displayMenu();
            choice = InputValidator::getValidInt("Enter your choice (0-11): ", 0, 11);
            
            switch (choice) {
                case 1: handleAddStudentAtFront(); break;
                case 2: handleAddStudentAtEnd(); break;
                case 3: handleAddStudentAfter(); break;
                case 4: handleDeleteFromFront(); break;
                case 5: handleDeleteFromEnd(); break;
                case 6: handleDeleteAfter(); break;
                case 7: studentList.displayAll(); break;
                case 8: studentList.displayAllAGrades(); break;
                case 9: studentList.displayOnlyOverallA(); break;
                case 10: studentList.displayConditionalStudents(); break;
                case 11: displayStatistics(); break;
                case 0: cout << "Exiting system. Goodbye!\n"; return;
            }
            
            if (choice != 0) {
                cout << "\nPress Enter to continue...";
                cin.get();
            }
            
        } while (choice != 0);
    }
};

// main function
int main() {
    try {
        StudentManagementSystem system;
        system.run();
    } catch (const exception& e) {
        cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}