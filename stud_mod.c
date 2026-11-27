#include "student.h"
#include <math.h>

static struct student *find_by_rollno(struct student *head, int rollno) {
    struct student *curr = head;
    while (curr != NULL) {
        if (curr->rollno == rollno) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

static void update_node(struct student *node) {
    printf("\nCurrent Details:\n");
    printf("Roll No.   : %d\n", node->rollno);
    printf("Name       : %s\n", node->name);
    printf("Percentage : %.2f\n\n", node->percentage);

    read_non_empty_name("Enter new name: ", node->name, sizeof(node->name));
    read_percentage("Enter new percentage (0.00 - 100.00): ", &node->percentage);
    printf("Record updated successfully.\n");
}

void modify_record(struct student *head) {
    if (head == NULL) {
        printf("No student records available to modify.\n");
        return;
    }

    printf("\nEnter which record to search for modification\n");
    printf("R/r : Search by roll number\n");
    printf("N/n : Search by name\n");
    printf("P/p : Search by percentage\n");
    printf("Enter your choice: ");
    char choice = read_choice();

    struct student *target = NULL;

    if (choice == 'R' || choice == 'r') {
        int rollno;
        if (!read_int("Enter roll number: ", &rollno) || rollno <= 0) {
            printf("Invalid roll number.\n");
            return;
        }
        target = find_by_rollno(head, rollno);
        if (target == NULL) {
            printf("Record with Roll No. %d not found.\n", rollno);
            return;
        }
    } else if (choice == 'N' || choice == 'n') {
        char target_name[NAME_LEN];
        read_non_empty_name("Enter name to search: ", target_name, sizeof(target_name));

        int match_count = 0;
        struct student *curr = head;
        while (curr != NULL) {
            if (strcmp(curr->name, target_name) == 0) {
                if (match_count == 0) {
                    printf("\nMatching records:\n");
                    printf("%-10s %-25s %-10s\n", "Roll No.", "Name", "Percentage");
                }
                printf("%-10d %-25s %.2f\n", curr->rollno, curr->name, curr->percentage);
                target = curr;
                match_count++;
            }
            curr = curr->next;
        }

        if (match_count == 0) {
            printf("No student record found with name '%s'.\n", target_name);
            return;
        } else if (match_count > 1) {
            int rollno;
            if (!read_int("Multiple records found. Enter roll number to modify: ", &rollno) || rollno <= 0) {
                printf("Invalid roll number.\n");
                return;
            }
            target = find_by_rollno(head, rollno);
            if (target == NULL) {
                printf("Record with Roll No. %d not found.\n", rollno);
                return;
            }
        }
    } else if (choice == 'P' || choice == 'p') {
        float target_pct;
        read_percentage("Enter percentage to search: ", &target_pct);

        int match_count = 0;
        struct student *curr = head;
        while (curr != NULL) {
            if (fabsf(curr->percentage - target_pct) < 0.005f) {
                if (match_count == 0) {
                    printf("\nMatching records:\n");
                    printf("%-10s %-25s %-10s\n", "Roll No.", "Name", "Percentage");
                }
                printf("%-10d %-25s %.2f\n", curr->rollno, curr->name, curr->percentage);
                target = curr;
                match_count++;
            }
            curr = curr->next;
        }

        if (match_count == 0) {
            printf("No student record found with percentage %.2f.\n", target_pct);
            return;
        } else if (match_count > 1) {
            int rollno;
            if (!read_int("Multiple records found. Enter roll number to modify: ", &rollno) || rollno <= 0) {
                printf("Invalid roll number.\n");
                return;
            }
            target = find_by_rollno(head, rollno);
            if (target == NULL) {
                printf("Record with Roll No. %d not found.\n", rollno);
                return;
            }
        }
    } else {
        printf("Invalid modification option.\n");
        return;
    }

    update_node(target);
}
