# Student Management System

A simple command-line (CLI) Student Management System written in C. The program allows managing student records using structures and file I/O with persistent storage in a text file (`students.txt`).

## Features

- **Add Student:** Add a new student with ID, Name, Surname, Major, and GPA (checks for duplicate IDs).
- **Delete Student:** Remove a student record by ID.
- **Show Students:** Display all registered students from the database (handles missing or empty files).
- **Update Student:** Modify an existing student's Name, Surname, Major, and GPA by ID.
- **Input & File Error Handling:** Prevents crashes when the file does not exist and handles invalid user input safely.

## Project Structure

- `program.c` — main source code with CLI menu and CRUD functions.
- `inst.h` — header file containing the `Student` structure and declarations.
- `students.txt` — text file used to store student records (created automatically when adding the first student).

## Compilation and Usage

Compile the project using GCC:

```bash
gcc program.c -o students