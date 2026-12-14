#include <stdio.h>
#include <stdlib.h>

struct Student {
    int roll_no;
    char name[20];
    float marks;
};

void inputStudents(struct Student *students, int start, int end) {
    int index;

    for (index = start; index < end; index++) {
        printf("Enter roll, name, marks: ");
        scanf("%d %19s %f",
              &students[index].roll_no,
              students[index].name,
              &students[index].marks);
    }
}

int main(void) {
    struct Student *students, *resized, *highest;
    int count, index, addChoice;
    float total = 0.0f;

    printf("Enter number of students: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        printf("Invalid number of students.\\n");
        return 1;
    }

    students = malloc(count * sizeof(struct Student));

    if (students == NULL) {
        printf("Memory allocation failed.\\n");
        return 1;
    }

    inputStudents(students, 0, count);
    highest = students;

    for (index = 0; index < count; index++) {
        total += students[index].marks;
        if (students[index].marks > highest->marks) {
            highest = &students[index];
        }
    }

    printf("\\nAverage marks: %.2f\\n", total / count);
    printf("Topper: %s (Roll %d, Marks %.2f)\\n",
           highest->name, highest->roll_no, highest->marks);

    printf("\\nAdd 2 more students? (1=Yes, 0=No): ");
    if (scanf("%d", &addChoice) != 1) {
        free(students);
        return 1;
    }

    if (addChoice == 1) {
        resized = realloc(students, (count + 2) * sizeof(struct Student));

        if (resized == NULL) {
            printf("Memory reallocation failed.\\n");
            free(students);
            return 1;
        }

        students = resized;
        inputStudents(students, count, count + 2);
        count += 2;
        total = 0.0f;

        for (index = 0; index < count; index++) {
            total += students[index].marks;
        }

        printf("Updated average marks: %.2f\\n", total / count);
    }

    free(students);
    return 0;
}
