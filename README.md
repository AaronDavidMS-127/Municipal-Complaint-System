# Municipal Complaint Management System

A console-based **Municipal Complaint Management System** developed using **C++ and Object-Oriented Programming (OOP)** concepts.

## 📌 Project Overview

The Municipal Complaint Management System is designed to provide an organized platform for handling public complaints related to essential civic services.

The system allows citizens to register complaints, enables the public to view registered complaints, and allows administrators to update complaint statuses.

The project demonstrates important C++ and OOP concepts including:

* Encapsulation
* Abstraction
* Inheritance
* Polymorphism
* Function Overloading
* Operator Overloading
* Templates
* STL Vector
* Dynamic Memory Allocation
* File Handling
* Exception Handling

## 👥 Modules

### 1. Citizen Portal

The Citizen Portal allows users to:

* Select a department
* Register a complaint
* Enter a unique complaint ID
* Enter citizen name
* Enter issue description
* Save complaint information to a file

Supported departments:

* Water Supply
* Electricity / Grid
* PWD / Roads

### 2. Public Dashboard

The Public Dashboard displays registered complaints in a formatted table.

It displays:

* Complaint ID
* Department
* Citizen Name
* Status
* Issue Description

### 3. Admin Panel

The Admin Panel allows administrators to:

* Search for a complaint using its ID
* Change the status to **IN-PROGRESS**
* Mark a complaint as **RESOLVED**
* Add remarks when resolving a complaint

## 🛠️ Technologies Used

* **Programming Language:** C++
* **Programming Paradigm:** Object-Oriented Programming
* **STL:** Vector, String, I/O Manipulators
* **File Handling:** `fstream`
* **Compiler:** GCC / MinGW / MSVC
* **IDE:** Code::Blocks / Visual Studio / VS Code

## 🏗️ Classes Used

### IComplaint

Interface that defines the common functions:

* `display()`
* `getDept()`

### Complaint

Base class that contains common complaint information such as:

* Complaint ID
* Citizen Name
* Issue
* Status

It also demonstrates:

* Encapsulation
* Function Overloading
* Operator Overloading
* Static Members

### Derived Classes

The following classes inherit from `Complaint`:

* `WaterDept`
* `ElectricityDept`
* `RoadDept`

These classes demonstrate inheritance and polymorphism.

### MunicipalityManager

The main controller class responsible for:

* Managing complaints
* Citizen Portal
* Public Dashboard
* Admin Panel
* File handling
* Dynamic memory management

## 📂 Project Files

```text
Municipal-Complaint-System/
│
├── main.cpp
├── complaints_log.txt
└── README.md
```

### `main.cpp`

Contains the complete C++ implementation of the Municipal Complaint Management System.

### `complaints_log.txt`

Stores complaint records using file handling. The file may initially be empty and will be populated when complaints are registered.

### `README.md`

Contains project information, features, technologies, and instructions for running the project.

## ▶️ How to Run

### Using GCC

Compile the program:

```bash
g++ main.cpp -o municipal
```

Run the program:

### Windows

```bash
municipal.exe
```

### Linux / macOS

```bash
./municipal
```

## 🖥️ Main Menu

When the program starts, the following menu is displayed:

```text
===============================
 MUNICIPAL SERVICES PORTAL
===============================
1. Citizen (Lodge)
2. Public (Dashboard)
3. Admin (Update)
4. Exit
Choice:
```

## 💾 File Handling

Complaint information is stored in:

```text
complaints_log.txt
```

The program uses file handling to preserve complaint information even after the program terminates.

## 🔑 OOP Concepts Demonstrated

| OOP Concept          | Implementation                              |
| -------------------- | ------------------------------------------- |
| Encapsulation        | Private data members in `Complaint`         |
| Abstraction          | `IComplaint` interface                      |
| Inheritance          | Department classes inherit from `Complaint` |
| Polymorphism         | Overridden `getDept()` and `display()`      |
| Function Overloading | `update()` functions                        |
| Operator Overloading | `operator==()` for complaint ID search      |

## ⚠️ Current Limitations

* The system uses a text file instead of a database.
* It does not include user authentication.
* It is designed for a local console environment.
* It does not currently provide a graphical user interface.
* Linear search is used for finding complaints.

## 🚀 Future Enhancements

The project can be extended with:

* Database integration
* User authentication
* Graphical User Interface (GUI)
* Web application
* Mobile application
* Notifications
* Analytics and reporting
* Network-based access

## 🎓 Academic Project

**Project:** Municipal Complaint Management System
**Language:** C++
**Course:** Object Oriented Programming
**Course Code:** 23CS213
**Academic Year:** 2025–2026

## 📚 References

1. Bjarne Stroustrup, *The C++ Programming Language*, 4th Edition.
2. Herbert Schildt, *C++: The Complete Reference*.
3. E. Balagurusamy, *Object Oriented Programming with C++*.
4. Robert C. Martin, *Clean Code*.
5. Grady Booch, James Rumbaugh, Ivar Jacobson, *The Unified Modeling Language User Guide*.
6. ISO/IEC 14882:2017, *Programming Languages — C++ Standard*.
