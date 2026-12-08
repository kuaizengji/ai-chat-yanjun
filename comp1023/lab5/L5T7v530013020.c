/* Name: L5T7v530013020.c Author: Li Yanjun Version: 1.0 Copyright: Copyright (c) 2026 Li Yanjun Description: This program reads a date and prints the date of the following day. */

#include <stdio.h>

struct Date
{
    int month;
    int day;
    int year;
};

struct Date findNextDay(struct Date current);

int is_leap(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int days_in_month(int month, int year)
{
    if (month == 2)
    {
        return is_leap(year) ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        return 30;
    }
    return 31;
}

struct Date findNextDay(struct Date current)
{
    struct Date next;

    next = current;
    if (current.day < days_in_month(current.month, current.year))
    {
        next.day = current.day + 1;
        return next;
    }

    /* The last day of a month rolls into day 1 of the next month. */
    next.day = 1;
    next.month = current.month + 1;
    if (next.month > 12)
    {
        next.month = 1;
        next.year = current.year + 1;
    }
    return next;
}

int main(void)
{
    struct Date current;
    struct Date next;
    int limit;

    printf("Input a date by the order of month, day, year: ");
    scanf("%d %d %d", &current.month, &current.day, &current.year);

    /* Reject a non-positive year before checking the month and day. */
    if (current.year <= 0)
    {
        printf("Warning! Year input should be positive.\n");
        return 0;
    }
    if (current.month < 1 || current.month > 12)
    {
        printf("Warning! Month input should be ranging in [1, 12].\n");
        return 0;
    }

    /* A day outside the real length of that month is not a calendar date. */
    limit = days_in_month(current.month, current.year);
    if (current.day < 1 || current.day > limit)
    {
        printf("Warning! Date input is not real.\n");
        return 0;
    }

    /* Ask findNextDay for the calendar day that follows this valid date. */
    next = findNextDay(current);
    printf("The next day of input date is %d/%d/%d.\n", next.month, next.day, next.year);
    return 0;
}
