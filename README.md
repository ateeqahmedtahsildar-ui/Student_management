# Student Record Management System

A modular, menu-driven C application for managing student records using a singly linked list, dynamic memory allocation, searching, sorting, list reversal, and persistent file storage.

## Project Structure

| File | Description |
| :--- | :--- |
| `student.h` | `struct student` definition, constants, and function prototypes |
| `stud_main.c` | Main menu loop, input validation helpers, sort, and reverse logic |
| `stud_add.c` | Dynamically allocates and inserts new records with the smallest unused positive roll number |
| `stud_del.c` | Deletes a record by roll number or name, and deletes all records from memory |
| `stud_show.c` | Displays all student records in a formatted table |
| `stud_mod.c` | Searches and modifies an existing record by roll number, name, or percentage |
| `stud_save.c` | Saves records to and loads records from `student.dat` (plain-text format) |
| `Makefile` | Automates compilation, execution, and cleanup |

## Features & Menu Options

- **`a / A`** — Add a new student record (auto-assigns the smallest unused positive roll number)
- **`d / D`** — Delete a record by roll number (`R/r`) or name (`N/n`, with disambiguation for duplicate names)
- **`s / S`** — Display all student records in tabular format
- **`m / M`** — Modify a record by roll number (`R/r`), name (`N/n`), or percentage (`P/p`)
- **`v / V`** — Save all current records to `student.dat`
- **`t / T`** — Sort the linked list by name alphabetically (`N/n`) or by percentage descending (`P/p`)
- **`l / L`** — Delete all records from memory (does not modify `student.dat` until explicitly saved)
- **`r / R`** — Reverse the singly linked list in-place by updating node pointers
- **`e / E`** — Exit the program with an option to Save & Exit (`S/s`) or Exit Without Saving (`E/e`)

## Prerequisites

- **GCC** (GNU Compiler Collection)
- **Make** (optional, for using the `Makefile`)

## Compilation

### Using `Makefile` (Recommended)
```bash
make
