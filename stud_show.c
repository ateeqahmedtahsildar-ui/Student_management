#include "student.h"

void show_records(const struct student *head) {
    if (head == NULL) {
        printf("No student records available.\n");
        return;
    }

    printf("\n%-10s %-25s %-10s\n", "Roll No.", "Name", "Percentage");
    printf("-----------------------------------------------\n");

    const struct student *curr = head;
    while (curr != NULL) {
        printf("%-10d %-25s %.2f\n", curr->rollno, curr->name, curr->percentage);
        curr = curr->next;
    }
}
