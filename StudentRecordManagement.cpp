// Student Record Management System - DSA Project
// C++ with vector, merge sort, binary search, file handling

#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

// Student class
class Student {
public:
    int studentId;
    string name;
    float marks;

    Student() : studentId(0), name(""), marks(0.0f) {}
    Student(int id, const string& n, float m) : studentId(id), name(n), marks(m) {}

    void display() const {
        cout << "| " << studentId
             << "\t| " << name
             << "\t\t| " << marks
             << "\t|" << endl;
    }
};

vector<Student> students;
const string FILE_NAME = "students.txt";

// load from file
void loadFromFile() {
    ifstream inFile(FILE_NAME);
    if (!inFile.is_open()) return;

    students.clear();
    int id;
    string name;
    float marks;

    while (inFile >> id >> name >> marks) {
        students.push_back(Student(id, name, marks));
    }
    inFile.close();
    cout << "[INFO] Loaded " << students.size() << " student(s) from file.\n";
}

// save to file
void saveToFile() {
    ofstream outFile(FILE_NAME);
    if (!outFile.is_open()) {
        cerr << "[ERROR] Could not open file for writing.\n";
        return;
    }
    for (int i = 0; i < (int)students.size(); i++) {
        outFile << students[i].studentId << " "
                << students[i].name << " "
                << students[i].marks << endl;
    }
    outFile.close();
}

// add student
void addStudent() {
    int id;
    string name;
    float marks;

    cout << "\n--- Add New Student ---\n";
    cout << "Enter Student ID: ";
    cin >> id;

    // check for duplicate id
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].studentId == id) {
            cout << "[ERROR] Student with ID " << id << " already exists.\n";
            return;
        }
    }

    cout << "Enter Student Name (no spaces): ";
    cin >> name;
    cout << "Enter Marks: ";
    cin >> marks;

    students.push_back(Student(id, name, marks));
    saveToFile();
    cout << "[SUCCESS] Student added successfully!\n";
}

// delete student by id
void deleteStudent() {
    int id;
    cout << "\n--- Delete Student ---\n";
    cout << "Enter Student ID to delete: ";
    cin >> id;

    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].studentId == id) {
            cout << "Deleting: ";
            students[i].display();
            students.erase(students.begin() + i);
            saveToFile();
            cout << "[SUCCESS] Student deleted successfully!\n";
            return;
        }
    }
    cout << "[ERROR] Student with ID " << id << " not found.\n";
}

// merge sort by id (for binary search)

// merge step
void mergeById(vector<Student>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Student> leftArr(n1);
    vector<Student> rightArr(n2);

    for (int i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        rightArr[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (leftArr[i].studentId <= rightArr[j].studentId) {
            arr[k] = leftArr[i];
            i++;
        } else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }
    while (i < n1) { arr[k] = leftArr[i]; i++; k++; }
    while (j < n2) { arr[k] = rightArr[j]; j++; k++; }
}

// recursive merge sort - O(n log n)
void mergeSortById(vector<Student>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortById(arr, left, mid);
        mergeSortById(arr, mid + 1, right);
        mergeById(arr, left, mid, right);
    }
}

// binary search - O(log n)
int binarySearch(const vector<Student>& arr, int target) {
    int low = 0;
    int high = (int)arr.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid].studentId == target)
            return mid;           // found
        else if (arr[mid].studentId < target)
            low = mid + 1;       // search right half
        else
            high = mid - 1;      // search left half
    }
    return -1; // not found
}

// search student using binary search
void searchStudent() {
    if (students.empty()) {
        cout << "[INFO] No students in the system.\n";
        return;
    }

    int id;
    cout << "\n--- Search Student (Binary Search) ---\n";
    cout << "Enter Student ID to search: ";
    cin >> id;

    // sort first
    mergeSortById(students, 0, (int)students.size() - 1);

    int index = binarySearch(students, id);

    if (index != -1) {
        cout << "\n[FOUND] Student Record:\n";
        cout << "---------------------------------------------\n";
        cout << "| ID\t| Name\t\t| Marks\t|\n";
        cout << "---------------------------------------------\n";
        students[index].display();
        cout << "---------------------------------------------\n";
    } else {
        cout << "[NOT FOUND] No student with ID " << id << " exists.\n";
    }
}

// merge sort by marks

// merge step
void mergeByMarks(vector<Student>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Student> leftArr(n1);
    vector<Student> rightArr(n2);

    for (int i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        rightArr[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (leftArr[i].marks >= rightArr[j].marks) {
            arr[k] = leftArr[i];
            i++;
        } else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }
    while (i < n1) { arr[k] = leftArr[i]; i++; k++; }
    while (j < n2) { arr[k] = rightArr[j]; j++; k++; }
}

// recursive merge sort - O(n log n)
void mergeSortByMarks(vector<Student>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortByMarks(arr, left, mid);
        mergeSortByMarks(arr, mid + 1, right);
        mergeByMarks(arr, left, mid, right);
    }
}

// show sorted by marks (descending)
void displaySortedByMarks() {
    if (students.empty()) {
        cout << "[INFO] No students in the system.\n";
        return;
    }

    vector<Student> sorted = students; // copy so original stays same
    mergeSortByMarks(sorted, 0, (int)sorted.size() - 1);

    cout << "\n===== Students Sorted by Marks (Descending) =====\n";
    cout << "-------------------------------------------------\n";
    cout << "| ID\t| Name\t\t| Marks\t|\n";
    cout << "-------------------------------------------------\n";
    for (int i = 0; i < (int)sorted.size(); i++) {
        sorted[i].display();
    }
    cout << "-------------------------------------------------\n";
}

// display all
void displayAll() {
    if (students.empty()) {
        cout << "\n[INFO] No students in the system.\n";
        return;
    }

    cout << "\n============ All Student Records ============\n";
    cout << "---------------------------------------------\n";
    cout << "| ID\t| Name\t\t| Marks\t|\n";
    cout << "---------------------------------------------\n";
    for (int i = 0; i < (int)students.size(); i++) {
        students[i].display();
    }
    cout << "---------------------------------------------\n";
    cout << "Total Students: " << students.size() << endl;
}

// main
int main() {
    loadFromFile(); // load data on startup

    int choice;

    cout << "\n=============================================\n";
    cout << "  Student Record Management System (DSA)     \n";
    cout << "=============================================\n";

    do {
        cout << "\n------------ MENU ------------\n";
        cout << "  1. Add Student\n";
        cout << "  2. Delete Student\n";
        cout << "  3. Search Student\n";
        cout << "  4. Display All\n";
        cout << "  5. Display Sorted by Marks\n";
        cout << "  6. Exit\n";
        cout << "------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: deleteStudent(); break;
            case 3: searchStudent(); break;
            case 4: displayAll(); break;
            case 5: displaySortedByMarks(); break;
            case 6:
                saveToFile(); // save before exiting
                cout << "\n[INFO] Data saved. Exiting program. Goodbye!\n";
                break;
            default:
                cout << "[ERROR] Invalid choice. Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}
