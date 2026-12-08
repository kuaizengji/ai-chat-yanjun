/* Name: L5T8v530013020.c Author: Li Yanjun Version: 1.0 Copyright: Copyright (c) 2026 Li Yanjun Description: This program reads student records and prints them sorted by name in ascending order. */

#include <stdio.h>
#include <string.h>

struct Student
{
    char name[50];
    int score;
    char major[50];
};

int main(void)
{
    struct Student students[500];
    struct Student temp;
    int count;
    int i;
    int j;

    printf("Input the number of students: ");
    scanf("%d", &count);

    /* Zero and negative counts cannot describe a student list. */
    if (count <= 0)
    {
        printf("Warning! Student number should be positive.\n");
        return 0;
    }

    /* Read each student as one name, one score, and one major. */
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
