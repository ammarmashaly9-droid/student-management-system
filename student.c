#include <stdio.h>
#include "student.h"

float compute_average(const Student *s)
{
    float total = 0.0f;

    for (int i = 0; i < NUM_GRADES; i++)
        total += s->grades[i];

    return total / NUM_GRADES;
}

float read_grade(int number)
{
    float grade;

    while (1)
    {
        printf("Enter grade %d (0-100): ", number);

        if (scanf("%f", &grade) != 1)
        {
            printf("Invalid input. Enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}

            continue;
        }

        if (grade >= 0.0f && grade <= 100.0f)
            return grade;

        printf("Grade must be between 0 and 100.\n");
    }
}

void print_student(const Student *s)
{
    printf("ID: %d | Name: %s | Grades: %.2f, %.2f, %.2f | Average: %.2f\n",
           s->id,
           s->name,
           s->grades[0],
           s->grades[1],
           s->grades[2],
           s->average);
}

void print_all(const Student *list, int count)
{
    if (count == 0)
    {
        printf("No students yet.\n");
        return;
    }

    for (const Student *current = list; current < list + count; current++)
        print_student(current);
}

Student *find_student(Student *list, int count, int id)
{
    for (int i = 0; i < count; i++)
    {
        if (list[i].id == id)
            return &list[i];
    }

    return NULL;
}

void swap_students(Student *a, Student *b)
{
    Student temp = *a;
    *a = *b;
    *b = temp;
}

void sort_by_average(Student *list, int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (list[i].average < list[j].average)
                swap_students(&list[i], &list[j]);
        }
    }
}

void update_grades(Student *s)
{
    printf("Updating grades for %s:\n", s->name);

    for (int i = 0; i < NUM_GRADES; i++)
        s->grades[i] = read_grade(i + 1);

    s->average = compute_average(s);

    printf("Grades updated successfully.\n");
}

int delete_student(Student *list, int *count, int id)
{
    Student *found = find_student(list, *count, id);

    if (found == NULL)
        return 0;

    while (found < list + *count - 1)
    {
        *found = *(found + 1);
        found++;
    }

    (*count)--;

    return 1;
}

void print_stats(const Student *list, int count)
{
    if (count == 0)
    {
        printf("No students available for statistics.\n");
        return;
    }

    const Student *highest = list;
    const Student *lowest = list;
    float total = 0.0f;

    for (const Student *current = list; current < list + count; current++)
    {
        total += current->average;

        if (current->average > highest->average)
            highest = current;

        if (current->average < lowest->average)
            lowest = current;
    }

    printf("Highest average: %s (%.2f)\n",
           highest->name, highest->average);

    printf("Lowest average: %s (%.2f)\n",
           lowest->name, lowest->average);

    printf("Class average: %.2f\n", total / count);
}

void add_student(Student *list, int *count)
{
    int id;

    if (*count >= MAX_STUDENTS)
    {
        printf("The student list is full.\n");
        return;
    }

    printf("Enter student ID: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID.\n");

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}

        return;
    }

    if (find_student(list, *count, id) != NULL)
    {
        printf("A student with this ID already exists.\n");
        return;
    }

    list[*count].id = id;

    printf("Enter student name: ");
    scanf(" %49[^\n]", list[*count].name);

    for (int i = 0; i < NUM_GRADES; i++)
        list[*count].grades[i] = read_grade(i + 1);

    list[*count].average = compute_average(&list[*count]);

    (*count)++;

    printf("Student added successfully.\n");
}
