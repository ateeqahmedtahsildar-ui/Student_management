#include "student.h"

static int delete_by_rollno(struct student **head, int rollno) {
    struct student *curr = *head;
    struct student *prev = NULL;

    while (curr != NULL) {
        if (curr->rollno == rollno) {
            if (prev == NULL) {
                *head = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            printf("Record with Roll No. %d deleted successfully.\n", rollno);
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }

    printf("Record with Roll No. %d not found.\n", rollno);
    return 0;
}

void delete_record(struct student **head) {
    if (*head == NULL) {
        printf("No student records available to delete.\n");
        return;
    }

    printf("\nR/r : Enter roll number to delete\n");
    printf("N/n : Enter name to delete\n");
    printf("Enter your choice: ");
    char choice = read_choice();

    if (choice == 'R' || choice == 'r') {
        int rollno;
        if (!read_int("Enter roll number to delete: ", &rollno) || rollno <= 0) {
            printf("Invalid roll number.\n");
            return;
        }
        delete_by_rollno(head, rollno);
    } else if (choice == 'N' || choice == 'n') {
        char target_name[NAME_LEN];
        read_non_empty_name("Enter name to delete: ", target_name, sizeof(target_name));

        int match_count = 0;
        int matched_rollno = -1;
        const struct student *curr = *head;

        while (curr != NULL) {
            if (strcmp(curr->name, target_name) == 0) {
                if (match_count == 0) {
                    printf("\nMatching records:\n");
                    printf("%-10s %-25s %-10s\n", "Roll No.", "Name", "Percentage");
                }
                printf("%-10d %-25s %.2f\n", curr->rollno, curr->name, curr->percentage);
                matched_rollno = curr->rollno;
                match_count++;
            }
            curr = curr->next;
        }

        if (match_count == 0) {
            printf("No student record found with name '%s'.\n", target_name);
        } else if (match_count == 1) {
            delete_by_rollno(head, matched_rollno);
        } else {
            int rollno;
            if (!read_int("Multiple records found. Enter roll number to delete: ", &rollno) || rollno <= 0) {
                printf("Invalid roll number.\n");
                return;
            }
            delete_by_rollno(head, rollno);
        }
    } else {
        printf("Invalid delete option.\n");
    }
}

void delete_all_records(struct student **head) {
    struct student *curr = *head;
    while (curr != NULL) {
        struct student *next = curr->next;
        free(curr);
        curr = next;
    }
    *head = NULL;
    printf("All student records deleted from memory.\n");
}
