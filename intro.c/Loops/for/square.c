
#include<stdio.h>
int main()
{
    int counter;
    int number=2;
    for (counter = 0; counter < 8; counter++) {
        printf(" %d ", number);
        number = (number) * 2;
    }
    return 0;
}