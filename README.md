# Student Grades Manager

A simple command-line application written in C to manage student records
and grades.

## Features

-   Add students with an ID, name, and three grades.
-   Prevent duplicate student IDs.
-   Validate grades (0--100).
-   Display all students and search by ID.
-   Calculate student averages.
-   Sort students by average (highest to lowest).
-   Update grades and delete student records.
-   Display class statistics: highest average, lowest average, and class
    average.

## Project Structure

``` text
student-manager/
├── Makefile
├── student.h
├── student.c
└── main.c
```

-   `student.h`: Student structure, constants, and function prototypes.
-   `student.c`: Student-management functions and calculations.
-   `main.c`: Main menu and user interaction.
-   `Makefile`: Build, run, and clean commands.

## Requirements

-   GCC
-   GNU Make
-   Linux terminal (or another environment with GCC and Make)

## Build

Run this command from the project directory:

``` bash
make
```

This creates the executable `students`.

## Run

``` bash
make run
```

Or run the executable directly:

``` bash
./students
```

## Menu Options

  Option   Description
  -------- -----------------------
  `1`      Add student
  `2`      Show all students
  `3`      Find student by ID
  `4`      Sort by average
  `5`      Update student grades
  `6`      Delete student
  `7`      Show class statistics
  `0`      Exit

## Clean

Remove the executable and object files:

``` bash
make clean
```

## Notes

-   The program supports up to 100 students.
-   Each student has three grades.
-   Each grade must be between 0 and 100.
-   Student records are stored in memory only. They are not saved
    permanently, so they are lost when the program exits.
