/*
 * Lab 6 Debug Challenge (Set B) 
 *
 * Compile:
 *   gcc -Wall -Wextra -std=c11 debug_task_setE.c -o debug_task_setE
 */

#include <stdio.h>
#include <string.h> // You might need this!

struct Student {
    int id;
    char name[20];
    double gpa;
    int grad_year;
};

// Task 1 (BUG): Find index of student with target_id using pointer arithmetic.
// Return index, or -1 if not found.
int find_student_index(const struct Student *students, int count, int target_id) {
    const struct Student *start = students;
    const struct Student *curr = students;
    const struct Student *end = students + count;

    while (curr < end) {
        if (curr->id == target_id) {
            return (int)(curr - start);
        }
        curr ++;
    }
    return -1;
}

// Task 2 (BUG): Calculate progress and update the student record.
// If the student is behind (low GPA), delay their graduation.
void update_student_record(struct Student *s) {
    int current_year = 2023;
    int years_enrolled = current_year - (s->grad_year - 4);
    
    if (years_enrolled > 2 && s->gpa < 3.0) {
        printf("%s is behind schedule. Delaying graduation.\n", s->name);
        s->grad_year += 1;  // Delay graduation by 1 year
    } 
    else {
        printf("%s is on track.\n", s->name);
    }
}

// Task 3 (BUG): Check if a student with a specific name exists.
// Returns 1 if found, 0 otherwise.
int has_student_name(const struct Student *students, int count, const char *target_name) {
    const struct Student *end = students + count;

    for (const struct Student *curr = students; curr < end; curr++) {
        // Comparing names
        if (strcmp(curr->name, target_name) == 0) {
            return 1;
        }
    }
    return 0;
}

int main(void) {
    struct Student roster[] = {
        {101, "Alice", 2.5, 2024}, // Should trigger delay (Grad year -> 2025)
        {102, "Bob", 3.8, 2025},   // Should trigger honors (ID -> 1102)
        {103, "Charlie", 3.9, 2024}
    };
    int n = (int)(sizeof(roster) / sizeof(roster[0]));

    // Test Task 1
    int idx = find_student_index(roster, n, 103);
    printf("find_student_index(roster, n, 103) = %d (expect 2)\n", idx);

    // Test Task 2
    update_student_record(&roster[0]);
    printf("Alice grad year: %d (expect 2025)\n", roster[0].grad_year);

		// Test Task 3
    printf("has_student_name(roster, n, \"Charlie\") = %d (expect 1)\n",
           has_student_name(roster, n, "Charlie"));
           
    return 0;
 }