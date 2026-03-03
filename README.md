# 📌 Student Record Management System (C++ – DSA Project)

## 📖 Description

A console-based application built using C++ to manage student records.
Implements core Data Structures concepts like:

- **Vector** (dynamic storage)
- **Merge Sort** (O(n log n))
- **Binary Search** (O(log n))
- **File Handling** using fstream

## 🚀 Features

- Add student
- Delete student
- Search student (Binary Search)
- Display all students
- Display students sorted by marks
- Persistent storage using file handling

## 🛠 Technologies Used

- C++
- STL Vector
- File I/O (fstream)

## ▶ How to Run

```bash
g++ StudentRecordManagement.cpp -o student
./student
```

## 📷 Sample Output

```
=============================================
  Student Record Management System (DSA)
=============================================

------------ MENU ------------
  1. Add Student
  2. Delete Student
  3. Search Student
  4. Display All
  5. Display Sorted by Marks
  6. Exit
------------------------------
Enter your choice: 1

--- Add New Student ---
Enter Student ID: 101
Enter Student Name (no spaces): Ayaz
Enter Marks: 89
[SUCCESS] Student added successfully!

------------ MENU ------------
Enter your choice: 4

============ All Student Records ============
---------------------------------------------
| ID	| Name		| Marks	|
---------------------------------------------
| 101	| Ayaz		| 89	|
| 102	| Priya		| 92	|
| 103	| Rahul		| 78	|
---------------------------------------------
Total Students: 3

------------ MENU ------------
Enter your choice: 3

--- Search Student (Binary Search) ---
Enter Student ID to search: 102

[FOUND] Student Record:
---------------------------------------------
| ID	| Name		| Marks	|
---------------------------------------------
| 102	| Priya		| 92	|
---------------------------------------------

------------ MENU ------------
Enter your choice: 5

===== Students Sorted by Marks (Descending) =====
-------------------------------------------------
| ID	| Name		| Marks	|
-------------------------------------------------
| 102	| Priya		| 92	|
| 101	| Ayaz		| 89	|
| 103	| Rahul		| 78	|
-------------------------------------------------

------------ MENU ------------
Enter your choice: 6

[INFO] Data saved. Exiting program. Goodbye!
```
