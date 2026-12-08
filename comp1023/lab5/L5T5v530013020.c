/* Name: L5T5v530013020.c Author: Li Yanjun Version: 1.0 Copyright: Copyright (c) 2026 Li Yanjun Description: This program appends one string to another without using the string library. */

#include <stdio.h>

char *gets(char *s);

void stringCombine(char *dest, char *src);

int main(void)
{
    char str1[256], str2[256];

    /* Read two lines and keep them without the newline characters. */
    gets(str1);
    gets(str2);

    /* Append the second line to the end of the first line. */
    stringCombine(str1, str2);

    /* puts adds the newline required by the sample output. */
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
