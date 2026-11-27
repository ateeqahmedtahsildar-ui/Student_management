#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DATA_FILE "student.dat"
#define NAME_LEN 50

struct student {
    int rollno;
    char name[NAME_LEN];
    float percentage;
    struct student *next;
};

/* Core module functions */
void add_record(struct student **head);
void delete_record(struct student **head);
void delete_all_records(struct student **head);
void show_records(const struct student *head);
void modify_record(struct student *head);
void save_records(const struct student *head);
void load_records(struct student **head);
void sort_records(struct student **head);
void reverse_records(struct student **head);

/* Input helper functions */
void read_line(char *buffer, size_t size);
char read_choice(void);
int read_int(const char *prompt, int *out);
int read_percentage(const char *prompt, float *out);
void read_non_empty_name(const char *prompt, char *out, size_t size);

#endif
