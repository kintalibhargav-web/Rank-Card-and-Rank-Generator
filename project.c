#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUBJECT_COUNT 6
#define NAME_LENGTH 100
#define MAX_STUDENTS 1000

static const char *subjects[SUBJECT_COUNT] = {
    "Subject 1", "Subject 2", "Subject 3",
    "Subject 4", "Subject 5", "Subject 6"
};

typedef struct {
    char name[NAME_LENGTH];
    int marks[SUBJECT_COUNT];
    int total;
    int rank;
    int input_order;
} Student;

static int compare_students(const void *left, const void *right)
{
    const Student *a = (const Student *)left;
    const Student *b = (const Student *)right;

    if (a->total < b->total) return 1;
    if (a->total > b->total) return -1;
    return a->input_order - b->input_order;
}

static const char *get_grade(double percentage)
{
    if (percentage >= 90.0) return "A+";
    if (percentage >= 80.0) return "A";
    if (percentage >= 70.0) return "B";
    if (percentage >= 60.0) return "C";
    if (percentage >= 50.0) return "D";
    if (percentage >= 35.0) return "E";
    return "F";
}

static int has_passed(const Student *student)
{
    int i;
    for (i = 0; i < SUBJECT_COUNT; ++i) {
        if (student->marks[i] < 35) return 0;
    }
    return 1;
}

static void print_report(FILE *output, const Student *student)
{
    int i;
    double percentage = student->total * 100.0 / (SUBJECT_COUNT * 100);

    fprintf(output, "\n========================================\n");
    fprintf(output, "              REPORT CARD\n");
    fprintf(output, "========================================\n");
    fprintf(output, "Student: %s\n", student->name);
    for (i = 0; i < SUBJECT_COUNT; ++i) {
        fprintf(output, "%-12s %3d / 100\n", subjects[i], student->marks[i]);
    }
    fprintf(output, "----------------------------------------\n");
    fprintf(output, "Total:      %d / %d\n", student->total, SUBJECT_COUNT * 100);
    fprintf(output, "Percentage: %.2f%%\n", percentage);
    fprintf(output, "Grade:      %s\n", get_grade(percentage));
    fprintf(output, "Result:      %s\n", has_passed(student) ? "PASS" : "FAIL");
    fprintf(output, "Class rank:  %d\n", student->rank);
    fprintf(output, "========================================\n");
}

int main(void)
{
    Student *students;
    int student_count;
    int i, j;
    double class_total = 0.0;
    int subject_top_scores[SUBJECT_COUNT] = {0};

    printf("Enter number of students (1-%d): ", MAX_STUDENTS);
    if (scanf("%d", &student_count) != 1 ||
        student_count < 1 || student_count > MAX_STUDENTS) {
        fprintf(stderr, "Invalid student count.\n");
        return 1;
    }

    students = (Student *)calloc((size_t)student_count, sizeof(Student));
    if (students == NULL) {
        fprintf(stderr, "Could not allocate memory for students.\n");
        return 1;
    }

    for (i = 0; i < student_count; ++i) {
        printf("\nEnter student %d name: ", i + 1);
        if (scanf(" %99[^\n]", students[i].name) != 1) {
            fprintf(stderr, "Could not read student name.\n");
            free(students);
            return 1;
        }

        students[i].input_order = i;
        students[i].total = 0;
        printf("Enter marks for %s (0-100):\n", students[i].name);
        for (j = 0; j < SUBJECT_COUNT; ++j) {
            printf("  %s: ", subjects[j]);
            if (scanf("%d", &students[i].marks[j]) != 1 ||
                students[i].marks[j] < 0 || students[i].marks[j] > 100) {
                fprintf(stderr, "Invalid mark. Enter a whole number from 0 to 100.\n");
                free(students);
                return 1;
            }
            students[i].total += students[i].marks[j];
            if (students[i].marks[j] > subject_top_scores[j]) {
                subject_top_scores[j] = students[i].marks[j];
            }
        }
        class_total += students[i].total;
    }

    qsort(students, (size_t)student_count, sizeof(Student), compare_students);
    for (i = 0; i < student_count; ++i) {
        students[i].rank = (i > 0 && students[i].total == students[i - 1].total)
            ? students[i - 1].rank : i + 1;
    }

    printf("\nClass report cards (ranked):\n");
    for (i = 0; i < student_count; ++i) {
        char filename[40];
        FILE *report_file;

        print_report(stdout, &students[i]);
        snprintf(filename, sizeof(filename), "report_%03d.txt", i + 1);
        report_file = fopen(filename, "w");
        if (report_file == NULL) {
            fprintf(stderr, "Could not create %s.\n", filename);
            free(students);
            return 1;
        }
        print_report(report_file, &students[i]);
        if (fclose(report_file) != 0) {
            fprintf(stderr, "Could not finish writing %s.\n", filename);
            free(students);
            return 1;
        }
        printf("Saved: %s\n", filename);
    }

    printf("\nSubject toppers:\n");
    for (j = 0; j < SUBJECT_COUNT; ++j) {
        int first_topper = 1;
        printf("%s (%d): ", subjects[j], subject_top_scores[j]);
        for (i = 0; i < student_count; ++i) {
            if (students[i].marks[j] == subject_top_scores[j]) {
                printf("%s%s", first_topper ? "" : ", ", students[i].name);
                first_topper = 0;
            }
        }
        printf("\n");
    }
    printf("\nClass average: %.2f%%\n",
           class_total * 100.0 / (student_count * SUBJECT_COUNT * 100));

    free(students);
    return 0;
}
