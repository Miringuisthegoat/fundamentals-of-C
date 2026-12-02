// This program demonstrates the use of a for loop in C to print numbers from 1 to 10.
#include<stdio.h>
int main()
{
    int counter;
    int number=10;
    for (counter = 6; counter > 0; counter--)
    {
        printf(" %d ", number);
        number=number-2;
    }
    return 0;
}