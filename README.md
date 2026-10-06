# Employee Management System

A basic command-line **Employee Management System** developed in C. The program allows users to manage employee records and perform basic salary-related calculations.

## Features

- Add new employees
- Delete employee records
- Update employee information
- Search employees by ID or name
- Calculate net salary
- Generate employee pay slips
- Find employees within a salary range
- Find employees with the highest salaries
- Calculate average salary
- Display all employee records
- Display company statistics
- Calculate total salary expenditure

## Employee Information

Each employee record contains:

- Employee ID
- Name
- Designation
- Department
- Date of Joining
- Basic Salary
- Increments
- Deductions

Net salary is calculated as:

```text
Net Salary = Basic Salary + Increments - Deductions
```

## Technologies Used

- **C**
- **Standard C Libraries**
- **File Handling**

## Data Storage

Employee records are stored in a text file named `employee_data.txt`.

## How to Run

Compile the program using a C compiler:

```bash
gcc main.c -o employee_management
```

Then run:

```bash
./employee_management
```

On Windows:

```bash
employee_management.exe
```

## Test Files

The various test files `test%.txt`, `test%.c`, and `sample.c` were created as temporary test files, and are not necessary for compiling the main code. I didn't realize at the time that such files should not be committed.

## Menu

The program provides options for:

```text
1.  Add Employee
2.  Delete Employee
3.  Update Employee
4.  Search Employee
5.  Calculate Net Salary
6.  Generate Pay Slip
7.  Count Employees in Salary Range
8.  Find Employees with Highest Salaries
9.  Calculate Average Salary
10. Display All Employees
11. Display Company Statistics
0.  Exit
```

## Author

Saransh

## Purpose

This project was developed as an assignment submision for **C programming, structures, functions, file handling, and basic data management** for the course IT101 through a practical command-line application.
