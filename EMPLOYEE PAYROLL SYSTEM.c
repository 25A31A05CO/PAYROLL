#include <stdio.h>
#include <stdlib.h>

struct Employee {
    int id;
    char name[50];
    float basic;
    int leaves;
    float hra, da, pf, leaveDed, gross, net;
};

void calculate(struct Employee *e) {
    e->hra = e->basic * 0.20;     // 20% HRA
    e->da  = e->basic * 0.10;     // 10% DA
    e->pf  = e->basic * 0.05;     // 5% PF
    e->leaveDed = e->leaves * 200;  // Rs.200 per leave

    e->gross = e->basic + e->hra + e->da;
    e->net = e->gross - e->pf - e->leaveDed;
}

void addEmployee() {
    struct Employee e;
    FILE *fp = fopen("payroll.txt", "a");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("\nEnter Employee ID: ");
    scanf("%d", &e.id);

    printf("Enter Employee Name: ");
    fflush(stdin);
    gets(e.name);

    printf("Enter Basic Salary: ");
    scanf("%f", &e.basic);

    printf("Enter Leaves Taken: ");
    scanf("%d", &e.leaves);

    calculate(&e);

    // ************** WRITE EACH VALUE IN NEW LINE **************
    fprintf(fp, "%d\n%s\n%.2f\n%d\n%.2f\n%.2f\n%.2f\n%.2f\n%.2f\n\n",
            e.id, e.name, e.basic, e.leaves,
            e.hra, e.da, e.pf, e.gross, e.net);

    fclose(fp);
    printf("\nEmployee Added Successfully!\n");
}

void displayEmployees() {
    struct Employee e;
    FILE *fp = fopen("payroll.txt", "r");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n=========== EMPLOYEE PAYROLL DETAILS ===========\n");

    // ************** READ EACH VALUE FROM NEW LINES **************
    while (fscanf(fp, "%d", &e.id) != EOF) {

        fscanf(fp, " %[^\n]", e.name);   // Read full name including spaces

        fscanf(fp, "%f", &e.basic);
        fscanf(fp, "%d", &e.leaves);
        fscanf(fp, "%f", &e.hra);
        fscanf(fp, "%f", &e.da);
        fscanf(fp, "%f", &e.pf);
        fscanf(fp, "%f", &e.gross);
        fscanf(fp, "%f", &e.net);

        printf("\nEmployee ID      : %d\n", e.id);
        printf("Name             : %s\n", e.name);
        printf("Basic Salary     : %.2f\n", e.basic);
        printf("Leaves Taken     : %d\n", e.leaves);
        printf("HRA              : %.2f\n", e.hra);
        printf("DA               : %.2f\n", e.da);
        printf("PF               : %.2f\n", e.pf);
        printf("Gross Salary     : %.2f\n", e.gross);
        printf("Net Salary       : %.2f\n", e.net);

        printf("-----------------------------------------\n");
    }

    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n===== EMPLOYEE PAYROLL SYSTEM =====\n");
        printf("1. Add Employee\n");
        printf("2. Display Employees\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayEmployees(); break;
            case 3: exit(0);
            default: printf("Invalid Choice!\n");
        }
    }

    return 0;
}

