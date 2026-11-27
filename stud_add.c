#include "student.h"

static int rollno_exists(const struct student *head, int rollno) {
    const struct student *curr = head;
    while (curr != NULL) {
        if (curr->rollno == rollno) {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

static int get_smallest_unused_rollno(const struct student *head) {
    int roll = 1;
    while (rollno_exists(head, roll)) {
        roll++;
    }
    return roll;
}

void add_record(struct student **head) {
    struct student *new_node = (struct student *)malloc(sizeof(struct student));
    if (new_node == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    new_node->rollno = get_smallest_unused_rollno(*head);
    read_non_empty_name("Enter student name: ", new_node->name, sizeof(new_node->name));
    read_percentage("Enter student percentage (0.00 - 100.00): ", &new_node->percentage);
    new_node->next = NULL;

    if (*head == NULL) {
        *head = new_node;
    } else {
        struct student *curr = *head;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = new_node;
    }

    printf("Record added successfully with Roll No. %d.\n", new_node->rollno);
}
