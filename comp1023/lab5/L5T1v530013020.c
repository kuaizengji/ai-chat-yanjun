/* Name: L5T1v530013020.c Author: Li Yanjun Version: 1.0 Copyright: Copyright (c) 2026 Li Yanjun Description: This program stores a stack in an array of five integers and supports push and pop. */

#include <stdio.h>

#define STACK_SIZE 5

int main(void)
{
    int stack[STACK_SIZE];
    int top;
    int action;
    int value;
    int i;

    /* The stack starts empty, so the next push is stored at index 0. */
    top = 0;

    while (1)
    {
        printf("Please choose action(1: Push 2: Pop  0: Exit): ");
        scanf("%d", &action);

        /* Action 0 ends the menu without changing the stack. */
        if (action == 0)
        {
            printf("Exiting the program\n");
            break;
        }

        if (action == 1)
        {
            /* A full stack is reported before reading another integer. */
            if (top >= STACK_SIZE)
            {
                printf("Unsuccessful push operation: Stack is full\n");
            }
            else
            {
                printf("Enter an integer to push: ");
                scanf("%d", &value);
                stack[top] = value;
                top++;
            }
        }
        else if (action == 2)
        {
            if (top <= 0)
            {
                printf("Unsuccessful pop operation: Stack is empty\n");
            }
            else
            {
                top--;
                printf("Popped: %d\n", stack[top]);
            }
        }

        /* Show every value that is still stored, from bottom to top. */
        printf("----------------------\n");
        printf("| Stack:");
        for (i = 0; i < top; i++)
        {
            printf(" %d", stack[i]);
        }
        printf("\n");
        printf("----------------------\n");
    }

    return 0;
}
