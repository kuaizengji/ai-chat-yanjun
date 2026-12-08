/* Name: L5T6v530013020.c Author: Li Yanjun Version: 1.0 Copyright: Copyright (c) 2026 Li Yanjun Description: This program reads three points and prints the circumference of the triangle they form. */

#include <stdio.h>
#include <math.h>

#define LINE_LENGTH(x1,x2,y1,y2) sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2))

struct Point
{
    double x;
    double y;
};

struct Triangle
{
    struct Point p1;
    struct Point p2;
    struct Point p3;
};

int main(void)
{
    struct Triangle triangle;
    double circumference;

    /* Store each typed coordinate in the corresponding vertex. */
    printf("Enter the coordinates of the 1st point: ");
    scanf("%lf, %lf", &triangle.p1.x, &triangle.p1.y);
    printf("Enter the coordinates of the 2nd point: ");
    scanf("%lf, %lf", &triangle.p2.x, &triangle.p2.y);
    printf("Enter the coordinates of the 3rd point: ");
    scanf("%lf, %lf", &triangle.p3.x, &triangle.p3.y);

    /* Add the three side lengths produced by the required macro. */
    circumference = LINE_LENGTH(triangle.p1.x, triangle.p2.x, triangle.p1.y, triangle.p2.y)
                  + LINE_LENGTH(triangle.p1.x, triangle.p3.x, triangle.p1.y, triangle.p3.y)
                  + LINE_LENGTH(triangle.p2.x, triangle.p3.x, triangle.p2.y, triangle.p3.y);

    /* Show six digits after the decimal point. */
    printf("the circumference of the triangle is %.6f.\n", circumference);
    return 0;
}
