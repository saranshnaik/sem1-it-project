#include <stdio.h>
#define FILENAME "test3.txt"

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

int empFound(int empID) {
    int found = 0;
    FILE *tempFile = fopen(FILENAME, "r");
    struct Employee tempEmp;
    while (fscanf(tempFile, "%d", &tempEmp.id) == 1) {
        if (tempEmp.id == empID) {
            found = 1;
            break;
        }
        fscanf(tempFile, "%*[^\n]");
    }
    fclose(tempFile);
    return found;
}

void addEmployee() {
    FILE *file = fopen(FILENAME, "a");
    struct Employee emp[100];
    int empNo = 20;

    printf("Enter Employee ID: ");
    scanf("%d", &emp[empNo].id); while (getchar() != '\n');
    if (empFound(emp[empNo].id)) {
        printf("Employee already exists! Try another ID.\n");
        return;
    }

    printf("Enter Name: ");
    scanf("%[^\n]s", emp[empNo].name); while (getchar() != '\n');
    printf("Enter Designation: "); 
    scanf("%[^\n]s", emp[empNo].designation); while (getchar() != '\n');
    printf("Enter Department: ");
    scanf("%[^\n]s", emp[empNo].department); while (getchar() != '\n');
    printf("Enter Date of Joining (YYYY-MM-DD): ");
    scanf("%s", emp[empNo].dateOfJoining); while (getchar() != '\n');
    printf("Enter Basic Salary: ");
    scanf("%f", &emp[empNo].basicSalary);
    printf("Enter Increments: ");
    scanf("%f", &emp[empNo].increments);
    printf("Enter Deductions: ");
    scanf("%f", &emp[empNo].deductions);

    fprintf(file, "%d\t%s\t%s\t%s\t%s\t%.2f\t%.2f\t%.2f\n", emp[empNo].id, emp[empNo].name, emp[empNo].designation, emp[empNo].department, emp[empNo].dateOfJoining, emp[empNo].basicSalary, emp[empNo].increments, emp[empNo].deductions);

    fclose(file);
    printf("\e[1;1H\e[2J");
    printf("Employee added successfully.\n");
}

int main() {
    addEmployee();
    return 0;
}
