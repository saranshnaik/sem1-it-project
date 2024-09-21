#include <stdio.h>
#include <string.h>
/*
Int: 4
Char: 1
Double: 8
Float: 4
Arr: 10 (char arr[10];)
*/

FILE *fp;

int empFound(char empID[4]) {
	int found = 0;
	char scannedID[4];
    char ch, a[40], b[40], c[40], d[40];
    float e, f, g;
    fseek(fp, 0, SEEK_SET);
	for (int i = 1; i <= 10; i++) {
        fscanf(fp, "%4s %35s %25s %25s %15s %f %f %f", scannedID, a, b, c, d, &e, &f, &g);
		if (scannedID == empID) {
			found = 1;
            break;
        }
	}
    return found;
}

int main() {
    printf("%-13s%-25s%-20s%-20s%-20s%-14s%-14s%-18s%-14s", "EmpID", "Name", "Designation", "Department", "Date of Joining", "Basic Salary", "Increments", "Deductions", "Net Salary");
    
    return 0;
}
