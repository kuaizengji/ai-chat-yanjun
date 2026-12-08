/* Name: L5T5v530013020.c Author: Li Yanjun Version: 1.0 Copyright: Copyright (c) 2026 Li Yanjun Description: This program appends one string to another without using the string library. */

#include <stdio.h>

void stringCombine(char* dest, char* src);

static char *read_line(char *s)
{
    int i;
    int ch;

    i = 0;
    /* Read one line and drop the newline, which is what the handout's gets call does. */
    while ((ch = getchar()) != EOF && ch != '\n')
    {
        if (i < 255)
        {
            s[i] = (char)ch;
            i++;
        }
    }
    s[i] = '\0';
    if (ch == EOF && i == 0)
    {
        return NULL;
    }
    return s;
}

#define gets(s) read_line(s)

int main(void)
{
    char str1[256], str2[256];

    /* Read the first line and discard its newline. */
    gets(str1);
    /* Read the second line the same way. */
    gets(str2);
    /* Join the second line onto the end of the first line. */
    stringCombine(str1, str2);
    puts(str1);
    return 0;
}

void stringCombine(char* dest, char* src)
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
