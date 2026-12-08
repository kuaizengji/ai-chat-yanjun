/* Name: L5T4v530013020.c Author: Li Yanjun Version: 1.0 Copyright: Copyright (c) 2026 Li Yanjun Description: This program practices array and pointer expressions and prints the first stored student. */

#include<stdio.h>
#include<string.h>
struct Student{
    char str[10];
    int marks;
};
int main()
{
    int values[5] = {5, 10, 15, 20, 22};
    char str[10], *p;
    int n = 0, i;
    struct Student stu[20], *ps;

    strcpy(str, "UVWXYZ");
    p = str;

    // print the third element in the array values using three different expressions.
    printf("%d %d %d\n", values[2], *(values + 2), *(2 + values));
    printf("%c %c\n", str[2], *(p + 2)); //print third char in str through str and p respectively
    printf("%s, %s\n", str, p); //print str string through str and p respectively
    for (i = 0; i < 20; i++) {
        scanf("%s %d", stu[i].str, &stu[i].marks); // read student's name and marks
        if (stu[i].marks == -1)
            break;
    }
    n = i -1;
    // with the following two statements, print out the name and marks throught ps
    ps = &stu[0];
    printf("first student\'s name:%s, marks:%d\n", ps->str, ps->marks);
    return 0;
}

/*
Sample run input:
Alice 1
End -1

Sample run output:
15 15 15
W W
UVWXYZ, UVWXYZ
first student's name:Alice, marks:1
*/
