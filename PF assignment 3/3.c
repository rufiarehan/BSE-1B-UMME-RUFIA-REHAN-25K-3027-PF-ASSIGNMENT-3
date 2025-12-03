#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char designation[50];
    float salary;
};

void displayEmployees(struct Employee e[], int n)
{
    printf("\nID\tName\t\tDesignation\tSalary\n");
    printf("-----------------------------------------------\n");
int i;
    for (i = 0; i < n; i++)
        printf("%d\t%s\t\t%s\t%.2f\n",
               e[i].id, e[i].name, e[i].designation, e[i].salary);
}

void findHighestSalary(struct Employee e[], int n)
{
    int index = 0;
int i;
    for (i = 1; i < n; i++)
        if (e[i].salary > e[index].salary)
            index = i;

    printf("\nHighest Salary Employee:\n");
    printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
           e[index].id, e[index].name, e[index].designation, e[index].salary);
}

void searchEmployee(struct Employee e[], int n)
{
    int choice;
    printf("\nSearch by 1-ID or 2-Name: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        int id;
        printf("Enter ID: ");
        scanf("%d", &id);
int i;
        for (i = 0; i < n; i++)
            if (e[i].id == id)
            {
                printf("\nEmployee Found:\nID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       e[i].id, e[i].name, e[i].designation, e[i].salary);
                return;
            }
        printf("Employee not found.\n");
    }
    else
    {
        char name[50];
        printf("Enter Name: ");
        scanf("%s", name);
int i;
        for (i = 0; i < n; i++)
            if (strcmp(e[i].name, name) == 0)
            {
                printf("\nEmployee Found:\nID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       e[i].id, e[i].name, e[i].designation, e[i].salary);
                return;
            }
        printf("Employee not found.\n");
    }
}

void updateLowSalaries(struct Employee e[], int n, float threshold)
{
	int i;
    for (i = 0; i < n; i++)
        if (e[i].salary < threshold)
            e[i].salary *= 1.10; 
}

int main()
{
    int n;
    printf("Enter number of employees: ");
    scanf("%d", &n);

    struct Employee e[n];
int i;
    for (i = 0; i < n; i++)
    {
        printf("\nEnter Employee %d details:\n", i + 1);
        printf("ID: ");
        scanf("%d", &e[i].id);
        printf("Name: ");
        scanf("%s", e[i].name);
        printf("Designation: ");
        scanf("%s", e[i].designation);
        printf("Salary: ");
        scanf("%f", &e[i].salary);
    }

    displayEmployees(e, n);
    findHighestSalary(e, n);
    searchEmployee(e, n);

    updateLowSalaries(e, n, 50000);

    return 0;
}

