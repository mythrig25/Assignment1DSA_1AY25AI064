#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[20];
    int emp_id;
    enum { FULL_TIME, CONTRACT } type;
    union {
        float salary;
        struct {
            float hourly_rate;
            int hours_worked;
        } contract_info;
    } pay;
} Employee;

int main(void) {
    Employee *employees;
    int count, i, empType;
    float salaryBill = 0.0f, payment;

    printf("Enter number of employees: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        printf("Invalid number of employees.\\n");
        return 1;
    }

    employees = malloc(count * sizeof(Employee));
    if (employees == NULL) {
        printf("Memory allocation failed.\\n");
        return 1;
    }

    for (i = 0; i < count; i++) {
        printf("\\nEmployee %d\\n", i + 1);

        printf("Enter name: ");
        scanf("%19s", employees[i].name);

        printf("Enter employee ID: ");
        scanf("%d", &employees[i].emp_id);

        printf("Enter type (0=Full-time, 1=Contract): ");
        if (scanf("%d", &empType) != 1 || (empType != 0 && empType != 1)) {
            printf("Invalid employee type.\\n");
            free(employees);
            return 1;
        }

        employees[i].type = (empType == 0) ? FULL_TIME : CONTRACT;

        if (employees[i].type == FULL_TIME) {
            printf("Enter monthly salary: ");
            scanf("%f", &employees[i].pay.salary);
        } else {
            printf("Enter hourly rate: ");
            scanf("%f", &employees[i].pay.contract_info.hourly_rate);

            printf("Enter hours worked: ");
            scanf("%d", &employees[i].pay.contract_info.hours_worked);
        }
    }

    printf("\\n========== EMPLOYEE PAYSLIPS ==========\\n");

    for (i = 0; i < count; i++) {
        if (employees[i].type == FULL_TIME) {
            payment = employees[i].pay.salary;
        } else {
            payment = employees[i].pay.contract_info.hourly_rate *
                      employees[i].pay.contract_info.hours_worked;
        }

        printf("\\nEmployee ID: %d\\n", employees[i].emp_id);
        printf("Name: %s\\n", employees[i].name);
        printf("Type: %s\\n",
               employees[i].type == FULL_TIME ? "Full-time" : "Contract");
        printf("Total Pay: %.2f\\n", payment);

        salaryBill += payment;
    }

    printf("\\nTotal Salary Bill: %.2f\\n", salaryBill);

    free(employees);
    return 0;
}
