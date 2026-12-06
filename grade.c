#include <stdio.h>

#define MAX_STUDENTS 30

struct student {
    char name[50];
    float score;
};

int main(void) {
    struct student students[MAX_STUDENTS];
    int n;

    printf("Enter the number of students: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_STUDENTS) {
        printf("Invalid number of students (enter 1-%d).\n", MAX_STUDENTS);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter name and score for student %d: ", i + 1);
        if (scanf("%49s %f", students[i].name, &students[i].score) != 2) {
            printf("Invalid student information.\n");
            return 1;
        }
    }

    /* Sort highest score first; equal scores retain input order. */
    for (int i = 1; i < n; i++) {
        struct student current = students[i];
        int j = i - 1;

        while (j >= 0 && students[j].score < current.score) {
            students[j + 1] = students[j];
            j--;
        }
        students[j + 1] = current;
    }

    int a_cutoff = (n * 30 + 50) / 100;
    int ab_cutoff = (n * 70 + 50) / 100;

    printf("\nRANK  NAME                      SCORE  GRADE\n");
    for (int i = 0; i < n; i++) {
        char grade = i < a_cutoff ? 'A' : i < ab_cutoff ? 'B' : 'C';
        printf("%-5d %-25s %6.2f  %c\n",
               i + 1, students[i].name, students[i].score, grade);
    }

    return 0;
}