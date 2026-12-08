/* Name: L5T2v530013020.c Author: Li Yanjun Version: 1.0 Copyright: Copyright (c) 2026 Li Yanjun Description: This program stores up to 50 integers and reports the first index of a searched value. */

#include <stdio.h>

#define ARRAY_SIZE 50

int main(void)
{
    int numbers[ARRAY_SIZE];
    int count;
    int value;
    int target;
    int index;
    int i;

    count = 0;
    printf("Please input a sequence of integers (end with -1): ");

    /* Read numbers until -1, and do not store the terminator. */
    while (count < ARRAY_SIZE && scanf("%d", &value) == 1 && value != -1)
    {
        numbers[count] = value;
        count++;
    }

    /* An immediate -1 means there is nothing to search. */
    if (count == 0)
    {
        printf("Array is empty.\n");
        return 0;
    }

    printf("Enter the number you want to search: ");
    scanf("%d", &target);

    /* Keep the smallest index when the target occurs more than once. */
    index = -1;
    for (i = 0; i < count; i++)
    {
        if (numbers[i] == target)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("%d Not found.\n", target);
    }
    else
    {
        printf("The index of %d in the array is %d.\n", target, index);
    }

    return 0;
}
