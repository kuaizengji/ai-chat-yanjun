/* Name: L5T5v530013020.c Author: Li Yanjun Version: 1.0 Copyright: Copyright (c) 2026 Li Yanjun Description: This program appends one string to another without using the string library. */

#include <stdio.h>

void stringCombine(char *dest, char *src);

void readLine(char *s, int size)
{
    int i;
    int ch;

    i = 0;
    /* Stop at newline or end of input, and do not store the newline. */
    while (i < size - 1 && (ch = getchar()) != EOF && ch != '\n')
    {
        s[i] = (char)ch;
        i++;
    }
    s[i] = '\0';
}

int main(void)
{
    char str1[256];
    char str2[256];

    /* Read the two lines that the sample input places on separate lines. */
    readLine(str1, 256);
    readLine(str2, 256);

    /* Append the second line to the end of the first line. */
    stringCombine(str1, str2);

    /* puts supplies the newline shown after the combined line. */
    puts(str1);
    return 0;
}

void stringCombine(char *dest, char *src)
{
    while (*dest != '\0')
    {
        dest++;
    }
    while (*src != '\0')
    {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
}
