//Haris Jawaid 25K-3005 BSE-1B
//Question 3

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char designation[50];
    int salary;
};

void displayEmployees(struct Employee empList[], int size) {
    printf("\n%-5s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
    printf("---------------------------------------------------------------\n");
    
    int i;
    for (i = 0; i < size; i++) {
        printf("%-5d %-20s %-20s %-10d\n",
               empList[i].id,
               empList[i].name,
               empList[i].designation,
               empList[i].salary);
    }
}

void findHighestSalary(struct Employee empList[], int size) {
    int i,maxIndex = 0;

    for (i = 1; i < size; i++) {
        if (empList[i].salary > empList[maxIndex].salary)
            maxIndex = i;
    }

    printf("\nEmployee with Highest Salary:\n");
    printf("%-5s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
    printf("---------------------------------------------------------------\n");

    printf("%-5d %-20s %-20s %-10d\n",
           empList[maxIndex].id,
           empList[maxIndex].name,
           empList[maxIndex].designation,
           empList[maxIndex].salary);
}

void searchEmployee(struct Employee empList[], int size) {
    int searchChoice;
    printf("\nSearch Employee by:\n");
    printf("1. ID\n");
    printf("2. Name\n");
    printf("Enter choice: ");
    scanf("%d", &searchChoice);
    getchar();

    if (searchChoice == 1) {
        int i,id;
        printf("Enter Employee ID: ");
        scanf("%d", &id);

        for (i = 0; i < size; i++) {
            if (empList[i].id == id) {
                printf("\nEmployee Found:\n");
                printf("%-5s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
                printf("---------------------------------------------------------------\n");
                printf("%-5d %-20s %-20s %-10d\n",
                       empList[i].id, empList[i].name, empList[i].designation, empList[i].salary);
                return;
            }
        }
        printf("\nEmployee with ID %d not found.\n", id);
    }

    else if (searchChoice == 2) {
        int i;
		char name[50];
        printf("Enter Employee Name: ");
        fgets(name, 50, stdin);
        name[strcspn(name, "\n")] = 0;
 
        for (i = 0; i < size; i++) {
            if (strcmp(empList[i].name, name) == 0) {
                printf("\nEmployee Found:\n");
                printf("%-5s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
                printf("---------------------------------------------------------------\n");
                printf("%-5d %-20s %-20s %-10d\n",
                       empList[i].id, empList[i].name, empList[i].designation, empList[i].salary);
                return;
            }
        }
        printf("\nEmployee with Name \"%s\" not found.\n", name);
    }

    else {
        printf("Invalid search option.\n");
    }
}

void giveBonus(struct Employee empList[], int size, int threshold) {
    int i;
	for (i = 0; i < size; i++) {
        if (empList[i].salary < threshold) {
            empList[i].salary = (int)(empList[i].salary * 1.10);  
        }
    }
    printf("\n10%% bonus applied to employees with salary below %d.\n", threshold);
}

int main() {
    int i,n;
    printf("Enter number of employees: ");
    scanf("%d", &n);
    getchar();

    struct Employee *employees = malloc(n * sizeof(struct Employee));

    if (!employees) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("\nEnter details for Employee %d\n", i + 1);

        printf("ID: ");
        scanf("%d", &employees[i].id);
        getchar();

        printf("Name: ");
        fgets(employees[i].name, 50, stdin);
        employees[i].name[strcspn(employees[i].name, "\n")] = 0;

        printf("Designation: ");
        fgets(employees[i].designation, 50, stdin);
        employees[i].designation[strcspn(employees[i].designation, "\n")] = 0;

        printf("Salary: ");
        scanf("%d", &employees[i].salary);
        getchar();
    }

    int choice;

    do {
        printf("\n\nMenu:\n");
        printf("1. Display all employees\n");
        printf("2. Find employee with highest salary\n");
        printf("3. Search employee (ID or Name)\n");
        printf("4. Apply 10%% bonus to employees below threshold\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                displayEmployees(employees, n);
                break;

            case 2:
                findHighestSalary(employees, n);
                break;

            case 3:
                searchEmployee(employees, n);
                break;

            case 4: {
                int threshold;
                printf("Enter salary threshold: ");
                scanf("%d", &threshold);
                giveBonus(employees, n, threshold);
                break;
            }

            case 5:
                printf("\nExiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 5);

    free(employees);
    return 0;
}
