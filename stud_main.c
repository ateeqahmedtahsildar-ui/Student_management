#include "student.h"

/* --- Input Helpers --- */

void read_line(char *buffer, size_t size) {
    if (fgets(buffer, (int)size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }
    } else {
        buffer[0] = '\0';
    }
}

char read_choice(void) {
    char buf[32];
    read_line(buf, sizeof(buf));
    for (size_t i = 0; buf[i] != '\0'; i++) {
        if (!isspace((unsigned char)buf[i])) {
            return buf[i];
        }
    }
    return '\0';
}

int read_int(const char *prompt, int *out) {
    char buf[64];
    char extra;
    printf("%s", prompt);
    read_line(buf, sizeof(buf));
    if (sscanf(buf, "%d %c", out, &extra) == 1) {
        return 1;
    }
    return 0;
}

int read_percentage(const char *prompt, float *out) {
    char buf[64];
    char extra;
    while (1) {
        printf("%s", prompt);
        read_line(buf, sizeof(buf));
        if (sscanf(buf, "%f %c", out, &extra) == 1 && *out >= 0.0f && *out <= 100.0f) {
            return 1;
        }
        printf("Invalid percentage. Please enter a value between 0.00 and 100.00.\n");
    }
}

void read_non_empty_name(const char *prompt, char *out, size_t size) {
    while (1) {
        printf("%s", prompt);
        read_line(out, size);

        /* Trim leading and trailing whitespace */
        char *start = out;
        while (*start && isspace((unsigned char)*start)) {
            start++;
        }
        if (start != out) {
            memmove(out, start, strlen(start) + 1);
        }
        size_t len = strlen(out);
        while (len > 0 && isspace((unsigned char)out[len - 1])) {
            out[--len] = '\0';
        }

        if (len > 0) {
            return;
        }
        printf("Name cannot be empty. Please try again.\n");
    }
}

/* --- Sort & Reverse Operations --- */

static int should_come_before(const struct student *a, const struct student *b, char mode) {
    if (mode == 'N' || mode == 'n') {
        return strcmp(a->name, b->name) < 0;
    }
    /* Descending order for percentage */
    return a->percentage > b->percentage;
}

void sort_records(struct student **head) {
    if (*head == NULL) {
        printf("No student records available to sort.\n");
        return;
    }

    printf("\nN/n : Sort with name\n");
    printf("P/p : Sort with percentage\n");
    printf("Enter your choice: ");
    char choice = read_choice();

    if (choice != 'N' && choice != 'n' && choice != 'P' && choice != 'p') {
        printf("Invalid sort option.\n");
        return;
    }

    /* Insertion sort by relinking nodes */
    struct student *sorted = NULL;
    struct student *curr = *head;

    while (curr != NULL) {
        struct student *next = curr->next;
        if (sorted == NULL || should_come_before(curr, sorted, choice)) {
            curr->next = sorted;
            sorted = curr;
        } else {
            struct student *temp = sorted;
            while (temp->next != NULL && !should_come_before(curr, temp->next, choice)) {
                temp = temp->next;
            }
            curr->next = temp->next;
            temp->next = curr;
        }
        curr = next;
    }

    *head = sorted;
    printf("Records sorted successfully.\n");
}

void reverse_records(struct student **head) {
    if (*head == NULL) {
        printf("No student records available to reverse.\n");
        return;
    }

    struct student *prev = NULL;
    struct student *curr = *head;
    struct student *next = NULL;

    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    *head = prev;
    printf("List reversed successfully.\n");
}

/* --- Main Menu --- */

static void display_menu(void) {
    printf("\n***** STUDENT RECORD MENU *****\n");
    printf("a/A : Add new record\n");
    printf("d/D : Delete a record\n");
    printf("s/S : Show the list\n");
    printf("m/M : Modify a record\n");
    printf("v/V : Save records\n");
    printf("e/E : Exit\n");
    printf("t/T : Sort the list\n");
    printf("l/L : Delete all the records\n");
    printf("r/R : Reverse the list\n");
    printf("Enter your choice: ");
}

int main(void) {
    struct student *head = NULL;
    load_records(&head);

    while (1) {
        display_menu();
        char choice = read_choice();

        switch (choice) {
            case 'a':
            case 'A':
                add_record(&head);
                break;
            case 'd':
            case 'D':
                delete_record(&head);
                break;
            case 's':
            case 'S':
                show_records(head);
                break;
            case 'm':
            case 'M':
                modify_record(head);
                break;
            case 'v':
            case 'V':
                save_records(head);
                break;
            case 't':
            case 'T':
                sort_records(&head);
                break;
            case 'l':
            case 'L':
                delete_all_records(&head);
                break;
            case 'r':
            case 'R':
                reverse_records(&head);
                break;
            case 'e':
            case 'E': {
                printf("\nS/s : Save and exit\n");
                printf("E/e : Exit without saving\n");
                printf("Enter your choice: ");
                char exit_choice = read_choice();

                if (exit_choice == 'S' || exit_choice == 's') {
                    save_records(head);
                    delete_all_records(&head);
                    printf("Exiting program.\n");
                    return 0;
                } else if (exit_choice == 'E' || exit_choice == 'e') {
                    delete_all_records(&head);
                    printf("Exiting without saving.\n");
                    return 0;
                } else {
                    printf("Invalid exit option. Returning to main menu.\n");
                }
                break;
            }
            default:
                printf("Invalid choice. Please select a valid menu option.\n");
                break;
        }
    }
}
