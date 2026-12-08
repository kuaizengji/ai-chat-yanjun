/* Name: L5T3v530013020.c Author: Li Yanjun Version: 1.0 Copyright: Copyright (c) 2026 Li Yanjun Description: This program reads an integer array and prints it in ascending order and then in descending order. */

#include <stdio.h>

int main(void)
{
    int n;
    int i;
    int j;
    int temp;

    printf("Input the size of the array: ");
    scanf("%d", &n);

    /* A non-positive size cannot describe an array. */
    if (n <= 0)
    {
        printf("Warning! Array size should be positive.\n");
        return 0;
    }

    int array[n];

    printf("Input %d integers of the array: ", n);
    for (i = 0; i < n; i++)
    {
        scanf("%d", &array[i]);
    }

    printf("The original array is:");
    for (i = 0; i < n; i++)
    {
        printf(" %d", array[i]);
    }
    printf("\n");

    /* Bubble sort places the array into non-decreasing order. */
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (array[j] > array[j + 1])
            {
                temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }

    printf("After sorting, the array in ascending order is:");
    for (i = 0; i < n; i++)
    {
        printf(" %d", array[i]);
    }
    printf("\n");

    /* Reverse the ascending array to obtain descending order. */
    for (i = 0; i < n / 2; i++)
    {
        temp = array[i];
        array[i] = array[n - 1 - i];
        array[n - 1 - i] = temp;
    }

    printf("After sorting, the array in descending order is:");
    for (i = 0; i < n; i++)
    {
        printf(" %d", array[i]);
    }
    printf("\n");

    return 0;
}
