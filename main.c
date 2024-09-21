#include <stdio.h>

struct Employee {
	char empID[4];
	char empName[30];
	char empDesig[20];
	char empDept[20];
	char dateOfJoining[10];
	float basicSalary;
	float increments;
	float deductions;
};

int empFound(char empID[4]);
void addRecord();
void deleteRecord(char empID[4]);
void updateRecord(char empID[4]);
int searchRecord(char empID[4]);

float netSalary(char empID[4]);
void payslip(char empID[4]);

int empCountSalary(float, float);
int highestSalary(int);
float avgSalary();
int countEmp(); 

FILE *fp;

int main() {
	fp = fopen("EmpDetails.txt", "r+");
	menu:
	printf("\nEMPLOYEE MANAGEMENT SYSTEM\n");
	printf("-------------------------------");
	printf("Choose an option:\n");
	printf("1.  Add Employee Record\n");
	printf("2.  Delete Employee Record\n");
	printf("3.  Update Employee Record\n");
	printf("4.  Search for Employee Record\n");
	printf("5.  Calculate Net Salary of Employee\n");
	printf("6.  Generate Payslip\n");
	printf("7.  Count Employees in Salary Range\n");
	printf("8.  Search for Highest Salaried Employees\n");
	printf("9.  Calculate Average Salary\n");
	printf("10. Count Total Number of Employees\n");
	printf("0.  End\n");
	
	int choice;
	scanf("%d", &choice);
	char empID[4];
	
	if (choice == 1) {
		addRecord();
		goto menu;
	}
	else if (choice == 2) {
		printf("Enter Employee ID: ");
		scanf("%s", empID);
		deleteRecord(empID);
		goto menu;
	}
	else if (choice == 3) {
		printf("Enter Employee ID: ");
		scanf("%s", empID);
		updateRecord(empID);
		goto menu;
	}
	else if (choice == 4) {
		printf("Enter Employee ID: ");
		scanf("%s", empID);	
		searchRecord(empID);
		goto menu;
	}
	else if (choice == 5) {
		printf("Enter Employee ID: ");
		scanf("%s", empID);
		netSalary(empID);
		goto menu;
	}
	else if (choice == 6) {
		printf("Enter Employee ID: ");
		scanf("%s", empID);
		payslip(empID);
		goto menu;
	}
	else if (choice == 7) {
		float start, end;
		printf("Enter start and end value: ");
		scanf("%f%f", &start, &end);
		empCountSalary(start, end);
		goto menu;
	}
	else if (choice == 8) {
		int n;
		printf("Enter number of highest salaries to display: ");
		scanf("%d", &n);
		highestSalary(n);
		goto menu;
	}
	else if (choice == 9) {
		avgSalary();
		goto menu;
	}
	else if (choice == 10) {
		countEmp();
		goto menu;
	}
	else if (choice == 0) {
		printf("Thank you!\n");
	}
	else {
		printf("Invalid choice entered!");
		goto menu;
	}
			
	return 0;
}

int empFound(char empID[4]) {
	int found = 0;
	int scannedID;
    char ch, a[40], b[40], c[40], d[40];
    float e, f, g;
    fseek(fp, 0, SEEK_SET);
	for (int i = 1; i <= countEmp(); i++) {
        fscanf(fp, "%d %s %s %s %s %f %f %f", &scannedID, a, b, c, d, &e, &f, &g);
		if (scannedID == empID) {
			found = 1;
            break;
        }
	}
    return found;
}

void addRecord() {
	int empCount = countEmp();
	int empNo = empCount + 1;
	struct Employee Emp[empNo];
	fseek(fp, 0, SEEK_END);

	//printf("Enter Employee details in the following order:\n");
	//printf("Employee ID, Name, Designation, Department, Date of Joining (YYYY-MM-DD), Basic Salary, Increments and Deductions\n");
	printf("Enter Employee ID: ");
	scanf("%d", &Emp[empNo].empID);
    while (getchar() != '\n');
	printf("Enter Employee's Name: ");
	scanf("%[^\n]30s", Emp[empNo].empName); while (getchar() != '\n');
	printf("Enter Employee's Designation: ");
	scanf("%[^\n]20s", Emp[empNo].empDesig); while (getchar() != '\n');
    printf("Enter Employee's Departent: ");
	scanf("%[^\n]20s", Emp[empNo].empDept); while (getchar() != '\n');
	printf("Enter Employee's Date of Joining (DD/MM/YYYY): ");
	scanf("%10s", Emp[empNo].dateOfJoining); while (getchar() != '\n');
	printf("Enter Employee's Basic Salary: ");
	scanf("%f", &Emp[empNo].basicSalary);
	printf("Enter Employee's Increments: ");
	scanf("%f", &Emp[empNo].increments);
	printf("Enter Employee's Deductions: ");
	scanf("%f", &Emp[empNo].deductions);	
	
	fprintf(fp, "%d\t%35s\t%25s\t%25s\t%15s\t%f\t%f\t%f\n", Emp[empNo].empID, Emp[empNo].empName, Emp[empNo].empDesig, Emp[empNo].empDept, Emp[empNo].dateOfJoining, Emp[empNo].basicSalary, Emp[empNo].increments, Emp[empNo].deductions);
	printf("Record added!\n");
}

void deleteRecord(char empID[4]) {
	if (!empFound(empID))
		printf("Employee not found!\n");
	else {
		int deleteID;
		//int a1[40], b1[40], c1[40], d1[40], a2[40], b2[40], c2[40], d2[40];
		//float e1, f1, g1, e2, f2, g2;
		FILE *temp = fopen("temp.txt", "w+");
		while (1) {
			fscanf(fp, "%d", &deleteID);
			fseek(fp, 36, SEEK_CUR);
			if (deleteID == empID)
				continue;
			fscanf("");
						
		}
	}
}

void updateRecord(char empID[4]) {
	//search record
	//goto empID
	//replace with new values
	printf("Enter updated Employee details in the following order:\n");
	printf("Employee ID, Name, Designation, Department, Date of Joining (YYYY-MM-DD), Basic Salary, Increments and Deductions\n");
	scanf("%d%[^\n]s%s%s%s%f%f%f", &empNo.empID, empNo.name, empNo.Desig, empNo.dateOfJoining, &empNo.basicSalary, &empNo.increments, &empNo.deductions);	
}

int searchRecord(char empID[4]) {
	int found = 1;
	//search record
	if (found) {
		printf("Employee found! Following are their details:\n");
		printf("%d\t%s\t%s\t%s\t%s\t%f\t%f\t%f", empNo.empID, empNo.name, empNo.Desig, empNo.dateOfJoining, empNo.basicSalary, empNo.increments, empNo.deductions);
	}
	else found = 0;
	return found;
}

int searchRecord(char empID[4]) {
	char ch;
	while (ch = fgetc(fp) != EOF) {
		
	}	
}

float netSalary(char empID[4]) {
	if (searchRecord(empID)) {
		
		float netSalary = basicSalary + increments - deductions;
		printf("Net salary of the Employee is %d\n", netSalary);
		return netSalary;
	} 
	else
		printf("Employee not found!\n");
}

void payslip(char empID[4]) {
	//fetch employee details
	printf("The Employee's payslip is as follows:\n");
	printf("Basic Salary: %f\n", basicSalary);
	printf("Increments: +%f\n", increments);
	printf("deductions: -%f\n", deductions);
	printf("Net Salary: %f\n", netSalary);
	
}

int empCountSalary(float start, float end) {
	//read each line
	// print salary if in range
	printf("");
}

int highestSalary(int num) {

}

float avgSalary() {
	float salaries[countEmp()];
	float sumSalaries = 0;
	for (int i = 0; i < countEmp(); i++)
		sumSalaries += salaries[i];
	float average = sumSalaries/countEmp();
}

int countEmp() {
	char ch;
	int lineCount;
	fseek(fp, 0, SEEK_SET);
	while(ch = fgetc(fp) != EOF) {
		if (ch == '\n')
			lineCount++;
	}
	return lineCount;
} 
