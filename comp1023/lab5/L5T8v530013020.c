/* Name: L5T8v530013020.c Author: Li Yanjun Version: 1.0 Copyright: Copyright (c) 2026 Li Yanjun Description: This program reads student records and prints them sorted by name in ascending order. */

#include <stdio.h>
#include <string.h>

#define NAME_LENGTH 50
#define MAJOR_LENGTH 50

struct Student
{
    char name[NAME_LENGTH];
    int score;
    char major[MAJOR_LENGTH];
};

int main(void)
{
    int count;
    int i;
    int j;
    struct Student temp;

    printf("Input the number of students: ");
    scanf("%d", &count);

    /* Zero and negative counts cannot describe a student list. */
    if (count <= 0)
    {
        printf("Warning! Student number should be positive.\n");
        return 0;
    }

    struct Student students[count];

    printf("Please input students' information:\n");
    for (i = 0; i < count; i++)
    {
        scanf("%s %d %s", students[i].name, &students[i].score, students[i].major);
    }

    /* Compare names with strcmp and swap whole student records. */
    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - 1 - i; j++)
        {
            if (strcmp(students[j].name, students[j + 1].name) > 0)
            {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    /* Print the sorted records in the same name-score-major order. */
    printf("The student list in ascending order by name is:\n");
    for (i = 0; i < count; i++)
    {
        printf("%s %d %s\n", students[i].name, students[i].score, students[i].major);
    }

    return 0;
}
