# Employee Management System

A command-line employee records manager written in C: add, search and update staff, and work out salaries and pay slips.

[![docker](https://github.com/saranshnaik/sem1-it-project/actions/workflows/docker.yml/badge.svg)](https://github.com/saranshnaik/sem1-it-project/actions/workflows/docker.yml)
![C](https://img.shields.io/badge/language-C-blue)
![Docker](https://img.shields.io/badge/docker-ready-2496ED)

## Demo

Output from the container, with the columns shortened for width (`10` = display all employees):

```text
-----EMPLOYEE MANAGEMENT SYSTEM-----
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
------------------------------------
Enter your choice: 10
Following are the employees in the company:
EmpID        Name           Designation   Department   Date of Joining   Basic Salary   Increments   Deductions   Net Salary
202211001    John Doe       Manager       Sales        2022-01-05        50000.00       2000.00      1500.00      50500.00
202211002    Jane Smith     Developer     IT           2022-02-10        60000.00       2500.00      2000.00      60500.00
```

A recorded GIF is not included yet: N/A.

## Problem

Small teams often keep staff records in spreadsheets, and salary maths is repeated by hand. This project was built by a team of five for the IT101 course (first-semester project). It keeps all records in one plain text file and does the salary calculations from it.

## Features

- Add, delete, update and search employees (by ID or name)
- Net salary calculation and a printable pay slip
- Count employees within a salary range
- List the top *n* highest salaries
- Average salary, total salary expenditure and company statistics
- Display all employee records

Each record has: ID, name, designation, department, date of joining, basic salary, increments, deductions.

```text
Net Salary = Basic Salary + Increments - Deductions
```

## Architecture

```mermaid
flowchart LR
    U[User at terminal] -->|menu choice 0-11| M[main loop in project.c]
    M --> F[feature functions<br/>add / delete / update / search /<br/>pay slip / stats / ranges]
    F <-->|fscanf / fprintf, tab-separated| D[(employee_data.txt)]
    F -->|printf| U
```

A single `main()` shows the menu and calls one function per option. Every function opens `employee_data.txt` itself, reads or rewrites it (deletes and updates go through a temporary file), and prints the result.

## Tech stack

| Part | Choice |
|---|---|
| Language | C (standard library only: `stdio.h`, `string.h`) |
| Storage | Tab-separated text file |
| Build | `gcc` 14 (Debian trixie) inside Docker |
| Runtime image | `debian:trixie-slim`, non-root user, about 118 MB |
| CI | GitHub Actions: build + smoke test on push, pull request and monthly |

## Quickstart (Docker)

```bash
git clone https://github.com/saranshnaik/sem1-it-project.git && cd sem1-it-project
docker build -t ems .
docker run -it --rm -v ems-data:/app/data ems
```

The image ships sample data. The `ems-data` volume keeps your changes between runs; drop `-v ems-data:/app/data` for a throwaway session. No environment variables or API keys are needed.

Run the smoke test (builds the image, lists employees, exits cleanly, checks the container is not root):

```bash
sh scripts/smoke-test.sh
```

## Local development (without Docker)

Needs a C compiler (`gcc` or `clang`) and a terminal that understands ANSI escape codes.

```bash
gcc -O2 -o ems project.c
./ems
```

Run it from the folder that contains `employee_data.txt`; the file is read from the current directory.

## Project structure

```text
project.c            final program shown to the panel (the one that is built)
employee_data.txt    sample records (tab-separated)
Dockerfile           multi-stage build, non-root runtime
scripts/smoke-test.sh  build + run + assert
.github/workflows/docker.yml  CI
main.c, sample.c, test*.c, test*.txt   earlier drafts and scratch files, kept for history
```

## Results / metrics

N/A: no evaluation. For reference, the sample data (21 employees) reports a total salary expenditure of 56,185,300.00 and an average of 2,675,490.50 (one record is a very high outlier).

## Limitations & roadmap

- `main.c` is an earlier draft and does **not** compile; use `project.c`.
- At most 100 employees can be held in memory at once (`emp[100]`).
- Little input validation; free-text fields containing tabs would corrupt the data file.
- Uses ANSI escape codes to clear the screen, so very old terminals will show stray characters.
- Roadmap: input validation, unique-ID checks, unit tests for the salary functions, a CSV import/export.

## References

- IT101 course project, first semester. Team: Pradeep, Shivangi, Mrunal, Namra and Saransh (names as noted in `project.c`).

## License

No license granted; all rights reserved.
