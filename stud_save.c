#include "student.h"

void save_records(const struct student *head) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("Error: Unable to open %s for writing.\n", DATA_FILE);
        return;
    }

    const struct student *curr = head;
    while (curr != NULL) {
        if (fprintf(fp, "%d|%s|%.2f\n", curr->rollno, curr->name, curr->percentage) < 0) {
            printf("Error: Failed while writing to %s.\n", DATA_FILE);
            fclose(fp);
            return;
        }
        curr = curr->next;
    }

    fclose(fp);
    printf("Records saved successfully to %s.\n", DATA_FILE);
}

void load_records(struct student **head) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        return; /* File does not exist yet; start with an empty list */
    }

    char line[128];
    struct student *tail = NULL;

    while (fgets(line, sizeof(line), fp) != NULL) {
        int rollno;
        char name[NAME_LEN];
        float percentage;

        if (sscanf(line, "%d|%49[^|]|%f", &rollno, name, &percentage) == 3) {
            struct student *new_node = (struct student *)malloc(sizeof(struct student));
            if (new_node == NULL) {
                printf("Memory allocation failed while loading records.\n");
                break;
            }

            new_node->rollno = rollno;
            strncpy(new_node->name, name, NAME_LEN - 1);
            new_node->name[NAME_LEN - 1] = '\0';
            new_node->percentage = percentage;
            new_node->next = NULL;

            if (*head == NULL) {
                *head = new_node;
                tail = new_node;
            } else {
                tail->next = new_node;
                tail = new_node;
            }
        }
    }

    fclose(fp);
}
