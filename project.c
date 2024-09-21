#include <stdio.h>
#include <string.h>

#define FILENAME "employee_data.txt"
#define ClearScreen printf("\033[H\033[J")

struct Employee {
	int id;
	char name[50];
	char designation[50];
	char department[50];
	char dateOfJoining[15];
	float basicSalary;
	float increments;
	float deductions;
};

// 1 Pradeep
// 2 Shivangi
// 3 Mrunal
// 4 Namra
// 5 Saransh

void addEmployee(); //3
void deleteEmployee(); //5
void updateEmployee(); //4
void searchEmployee(); 
void netSalary(); //3
void generatePaySlip(); //5
void countEmployeesInSalaryRange(); //1
void highestSalaries(); //5
float averageSalary(); //1
void companyStats(); //2

int empFound(int); //5
int countEmployees(); //2
void displayEmployees(); //4
float salaryExpenditure(); //2
void displayMenu(); //2


struct Employee emp[100];

int main() {
	ClearScreen;
	while (1) {
		displayMenu();
		int choice = -1;
		printf("Enter your choice: ");
		scanf("%d", &choice); while (getchar() != '\n');
		ClearScreen;
		if (choice == 1)
			addEmployee();
		else if (choice == 2)
			deleteEmployee();
		else if (choice == 3)
			updateEmployee();
		else if (choice == 4)
			searchEmployee();
		else if (choice == 5)
			netSalary();
		else if (choice == 6)
			generatePaySlip();
		else if (choice == 7)
			countEmployeesInSalaryRange();
		else if (choice == 8)
			highestSalaries();
		else if (choice == 9)
			averageSalary();
		else if (choice == 10)
			displayEmployees();
		else if (choice == 11)
			companyStats();
		else if (choice == 0) {
			ClearScreen;
			printf("Exiting program...\n");
			printf("Program finished.\n");
			break;
		}
		else
			printf("Invalid choice. Please try again.\n");
	}
	return 0;
}


int empFound(int empID) {
	int found = 0;
	FILE *file = fopen(FILENAME, "r");
	struct Employee emp;
	while (fscanf(file, "%d", &emp.id) == 1) {
		if (emp.id == empID) {
			found = 1;
			break;
		}
		fscanf(file, "%*[^\n]");
	}
	fclose(file);
	return found;
}


int countEmployees() {
	FILE *file = fopen(FILENAME, "r");
	struct Employee emp;
	int count = 0;
	while (fscanf(file, "%d\t%[^\t]\t%[^\t]\t%[^\t]\t%[^\t]\t%f\t%f\t%f", &emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, &emp.basicSalary, &emp.increments, &emp.deductions) == 8) {
			count++;
	}
	fclose(file);
	return count;
}

void addEmployee() {
	FILE *file = fopen(FILENAME, "a");
	struct Employee emp;
	int empID;

	printf("Enter Employee ID: ");
	scanf("%d", &empID); while (getchar() != '\n');
	if (empFound(empID)) {
		printf("Employee already exists! Try another ID.\n");
		return;
	}
	emp.id = empID;

	printf("Enter Name: ");
	scanf("%[^\n]s", emp.name); while (getchar() != '\n');
	printf("Enter Designation: "); 
	scanf("%[^\n]s", emp.designation); while (getchar() != '\n');
	printf("Enter Department: ");
	scanf("%[^\n]s", emp.department); while (getchar() != '\n');
	printf("Enter Date of Joining (YYYY-MM-DD): ");
	scanf("%s", emp.dateOfJoining); while (getchar() != '\n');
	printf("Enter Basic Salary: ");
	scanf("%f", &emp.basicSalary);
	printf("Enter Increments: ");
	scanf("%f", &emp.increments);
	printf("Enter Deductions: ");
	scanf("%f", &emp.deductions);
		
	fprintf(file, "%d\t%s\t%s\t%s\t%s\t%.2f\t%.2f\t%.2f\n", emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, emp.basicSalary, emp.increments, emp.deductions);

	fclose(file);
	ClearScreen;
	printf("Employee added successfully.\n");
}


void deleteEmployee() {
	FILE *file = fopen(FILENAME, "r");
	int empID;
	printf("Enter Employee ID to delete: ");
	scanf("%d", &empID);

	FILE *tempFile = fopen("temp.txt", "w");
	struct Employee emp;

	if (empFound(empID)) {
		while (fscanf(file, "%d\t%[^\t]\t%[^\t]\t%[^\t]\t%[^\t]\t%f\t%f\t%f", &emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, &emp.basicSalary, &emp.increments, &emp.deductions) == 8) {
			if (emp.id == empID)
				continue;
			fprintf(tempFile, "%d\t%s\t%s\t%s\t%s\t%.2f\t%.2f\t%.2f\n", emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, emp.basicSalary, emp.increments, emp.deductions);
			fflush(tempFile);
		}
		fclose(file);
		fclose(tempFile);
		remove(FILENAME);
		rename("temp.txt", FILENAME);
		printf("Employee deleted successfully.\n");
	}
	else {
		remove("temp.txt");
		printf("Employee not found! Try another ID.\n");
	}
}


void updateEmployee() {
	FILE *file = fopen(FILENAME, "r");

	int empID;
	printf("Enter Employee ID to update: ");
	scanf("%d", &empID); while (getchar() != '\n');

	FILE *tempFile = fopen("temp.txt", "w");
	struct Employee emp;

	if (!empFound(empID)) {
		printf("Employee not found! Try another ID.\n");
		return;
	}

	if (empFound(empID)) {
		while (fscanf(file, "%d\t%[^\t]\t%[^\t]\t%[^\t]\t%[^\t]\t%f\t%f\t%f", &emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, &emp.basicSalary, &emp.increments, &emp.deductions) == 8) {
			if (emp.id == empID) {
				printf("Existing Details of %s are as follows:\n", emp.name);
				printf("Name: %s\n", emp.name);
				printf("Designation: %s\n", emp.designation);
				printf("Department: %s\n", emp.department);
				printf("Date of Joining: %s\n", emp.dateOfJoining);
				printf("Basic Salary: %.2f\n", emp.basicSalary);
				printf("Increments: %.2f\n", emp.increments);
				printf("Deductions: %.2f\n", emp.deductions);
				printf("\n");
				printf("Enter updated Name: ");
				scanf("%[^\n]s", emp.name); while (getchar() != '\n');
				printf("Enter updated Designation: ");
				scanf("%[^\n]s", emp.designation); while (getchar() != '\n');
				printf("Enter updated Department: ");
				scanf("%[^\n]s", emp.department); while (getchar() != '\n');
				printf("Enter updated Date of Joining (YYYY-MM-DD): ");
				scanf("%[^\n]s", emp.dateOfJoining); while (getchar() != '\n');
				printf("Enter updated Basic Salary: ");
				scanf("%f", &emp.basicSalary);
				printf("Enter updated Increments: ");
				scanf("%f", &emp.increments);
				printf("Enter updated Deductions: ");
				scanf("%f", &emp.deductions);
			}
			fprintf(tempFile, "%d\t%s\t%s\t%s\t%s\t%.2f\t%.2f\t%.2f\n", emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, emp.basicSalary, emp.increments, emp.deductions);
			fflush(file);
			fflush(tempFile);
		}

		fclose(file);
		fclose(tempFile);
		remove(FILENAME);
		rename("temp.txt", FILENAME);
		ClearScreen;
		printf("Employee updated successfully.\n");
	}
	else {
		remove("temp.txt");
		printf("Employee not found! Try another ID.\n");
	}
}


void searchEmployee() {
	int choice, empID, found = 0;
	char empName[50];
	while (1) {
		printf("Enter 1 to search by ID, 2 to search by name: ");
		scanf("%d", &choice); while (getchar() != '\n');
		if (choice == 1) {
			printf("Enter Employee ID: ");
			scanf("%d", &empID);
			break;
		}
		else if (choice == 2) {
			printf("Enter employee name: ");
			scanf("%[^\n]s", empName); while (getchar() != '\n');
			break;
		} 
		else
			ClearScreen;
			printf("Invalid choice.\n");
	}
	
	FILE *file = fopen(FILENAME, "r");
	struct Employee emp;

	while (fscanf(file, "%d\t%[^\t]\t%[^\t]\t%[^\t]\t%[^\t]\t%f\t%f\t%f", &emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, &emp.basicSalary, &emp.increments, &emp.deductions) == 8) {
		if (emp.id == empID || strstr(emp.name, empName)) {
			found = 1;
			printf("\nEmployee found! Following are their details:\n");
			printf("ID: %d\n", emp.id);
			printf("Name: %s\n", emp.name);
			printf("Designation: %s\n", emp.designation);
			printf("Department: %s\n", emp.department);
			printf("Date of Joining: %s\n", emp.dateOfJoining);
			printf("Basic Salary: %.2f\n", emp.basicSalary);
			printf("Increments: %.2f\n", emp.increments);
			printf("Deductions: %.2f\n", emp.deductions);
		}
	}
	fclose(file);
	if (found == 0) {
		printf("Employee not found.\n");
	}
}


void netSalary() {
	FILE *file = fopen(FILENAME, "r");
	struct Employee emp;
	int empID;
	printf("Enter Employee ID: ");
	scanf("%d", &empID);
	if (empFound(empID)) {
		while (fscanf(file, "%d\t%[^\t]\t%[^\t]\t%[^\t]\t%[^\t]\t%f\t%f\t%f", &emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, &emp.basicSalary, &emp.increments, &emp.deductions) == 8) {
			if (emp.id == empID) {
				float netSalary = emp.basicSalary + emp.increments - emp.deductions;
				printf("Basic Salary = %.2f, Increments = %.2f, Deductions = %.2f\n", emp.basicSalary, emp.increments, emp.deductions);
				printf("Net Salary = Basic Salary + Increments - Deductions = %.2f\n", netSalary);
				break;
			}
		}
	}
	else
		printf("Employee not found! Try another ID.\n");
}


void generatePaySlip() {
	FILE *file = fopen(FILENAME, "r");
	struct Employee emp;
	int empID;
	printf("Enter Employee ID: ");
	scanf("%d", &empID);
	if (!empFound(empID)) {
		printf("Employee not found! Try another ID.\n");
		return;
	}

	while (fscanf(file, "%d\t%[^\t]\t%[^\t]\t%[^\t]\t%[^\t]\t%f\t%f\t%f", &emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, &emp.basicSalary, &emp.increments, &emp.deductions) == 8) {
		if (emp.id == empID) {
			float netSalary = emp.basicSalary + emp.increments - emp.deductions;
			printf("\nPay Slip for Employee ID %d\n", emp.id);
			printf("----------------------------\n");
			printf("Employee Name: %s\n", emp.name);
			printf("Designation: %s\n", emp.designation);
			printf("Department: %s\n", emp.department);
			printf("Date of Joining: %s\n", emp.dateOfJoining);
			printf("\nEarnings:\n");
			printf("Basic Salary: %.2f\n", emp.basicSalary);
			printf("Increments: %.2f\n", emp.increments);
			printf("Deductions: %.2f\n", emp.deductions);
			printf("\nNet Salary: %.2f\n", netSalary);
			break;
		}
	}

	fclose(file);
}


void countEmployeesInSalaryRange() {
	FILE *file = fopen(FILENAME, "r");
	struct Employee emp;
	int count = 0;
	float minSalary, maxSalary;
	printf("Enter lower limit: ");
	scanf("%f", &minSalary);
	printf("Enter upper limit: ");
	scanf("%f", &maxSalary);
	
	printf("%-13s%-25s%-20s%-20s%-20s%-14s%-14s%-18s%-14s\n", "EmpID", "Name", "Designation", "Department", "Date of Joining", "Basic Salary", "Increments", "Deductions", "Net Salary");
	while (fscanf(file, "%d\t%[^\t]\t%[^\t]\t%[^\t]\t%[^\t]\t%f\t%f\t%f", &emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, &emp.basicSalary, &emp.increments, &emp.deductions) == 8) {
		float netSalary = emp.basicSalary + emp.increments - emp.deductions;
		if (netSalary >= minSalary && netSalary <= maxSalary) {
			printf("%-13d%-25s%-20s%-20s%-20s%-14.2f%-14.2f%-18.2f%-14.2f\n", emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, emp.basicSalary, emp.increments, emp.deductions, netSalary);
			count++;
		}
	}
	fclose(file);
	printf("There are %d employees having salaries between %.2f and %.2f\n", count, minSalary, maxSalary);
}


void highestSalaries() {
	FILE *file = fopen(FILENAME, "r");
	int count = 0, n;
	printf("Enter number of highest salaries to display: ");
	scanf("%d", &n);

	while (fscanf(file, "%d\t%[^\t]\t%[^\t]\t%[^\t]\t%[^\t]\t%f\t%f\t%f", &emp[count].id, emp[count].name, emp[count].designation, emp[count].department, emp[count].dateOfJoining, &emp[count].basicSalary, &emp[count].increments, &emp[count].deductions) == 8) {
		count++;
	}
	fclose(file);
	
	for (int i = 0; i < count - 1; i++) {
		for (int j = 0; j < count - i - 1; j++) {
			float salary1 = emp[j].basicSalary + emp[j].increments - emp[j].deductions;
			float salary2 = emp[j + 1].basicSalary + emp[j + 1].increments - emp[j + 1].deductions;
			if (salary1 < salary2) {
				struct Employee temp = emp[j];
				emp[j] = emp[j + 1];
				emp[j + 1] = temp;
			}
		}
	}

	printf("Employees with Highest Salaries:\n");
	for (int i = 0; i < n && i < count; i++) {
		printf("ID: %d, Name: %s, Salary: %.2f\n", emp[i].id, emp[i].name, emp[i].basicSalary + emp[i].increments - emp[i].deductions);
	}
}


float averageSalary() {
	FILE *file = fopen(FILENAME, "r");
	struct Employee emp;
	float totalSalary = 0;

	while (fscanf(file, "%d\t%[^\t]\t%[^\t]\t%[^\t]\t%[^\t]\t%f\t%f\t%f", &emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, &emp.basicSalary, &emp.increments, &emp.deductions) == 8) {
		totalSalary += emp.basicSalary + emp.increments - emp.deductions;
	}
	float averageSalary = totalSalary / countEmployees();
	fclose(file);
	if (countEmployees() > 0) {
		printf("Average Salary of all employees: %.2f\n", averageSalary);
	} 
	else
		printf("No employees found.\n");
}


float salaryExpenditure() {
	FILE *file = fopen(FILENAME, "r");
	float totalSalary = 0;
	struct Employee emp;

	while (fscanf(file, "%d\t%[^\t]\t%[^\t]\t%[^\t]\t%[^\t]\t%f\t%f\t%f", &emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, &emp.basicSalary, &emp.increments, &emp.deductions) == 8) {
		totalSalary += emp.basicSalary + emp.increments - emp.deductions;
	}
	fclose(file);
	return totalSalary;
}


void companyStats() {
	printf("Following are the statistics of the company:\n");
	printf("Total Employees: %d\n", countEmployees());
	printf("Total salary expenditure: %.2f\n", salaryExpenditure());
	averageSalary();
}


void displayMenu() {
	printf("\n-----EMPLOYEE MANAGEMENT SYSTEM-----\n");
	printf("1.  Add Employee\n");
	printf("2.  Delete Employee\n");
	printf("3.  Update Employee\n");
	printf("4.  Search Employee\n");
	printf("5.  Calculate Net Salary\n");
	printf("6.  Generate Pay Slip\n");
	printf("7.  Count Employees in Salary Range\n");
	printf("8.  Find Employees with Highest Salaries\n");
	printf("9.  Calculate Average Salary\n");
	printf("10. Display All Employees\n");
	printf("11. Display Company Statistics\n");
	printf("0.  Exit\n");
	printf("------------------------------------\n\n");
}


void displayEmployees() {
	FILE *file = fopen(FILENAME, "r");
	struct Employee emp;
	printf("Following are the employees in the company:\n");
	printf("%-13s%-25s%-20s%-20s%-20s%-14s%-14s%-18s%-14s\n", "EmpID", "Name", "Designation", "Department", "Date of Joining", "Basic Salary", "Increments", "Deductions", "Net Salary");
	while (fscanf(file, "%d\t%[^\t]\t%[^\t]\t%[^\t]\t%[^\t]\t%f\t%f\t%f", &emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, &emp.basicSalary, &emp.increments, &emp.deductions) == 8) {
		float netSalary = emp.basicSalary + emp.increments - emp.deductions;
		printf("%-13d%-25s%-20s%-20s%-20s%-14.2f%-14.2f%-18.2f%-14.2f\n", emp.id, emp.name, emp.designation, emp.department, emp.dateOfJoining, emp.basicSalary, emp.increments, emp.deductions, netSalary);
	}
	fclose(file);
}

