#include<stdio.h>
int main()
{
    int counter;
    float store[8],sum,average;
    sum = 0;
    for (counter = 0; counter <=5; counter++) {
        printf("Enter number:\n");
        scanf("%f", &store[counter]);

        sum = store[counter];
    }
    average = sum / 6;

    store [6] = sum;
    store [7] = average;
    printf("Sum: %f\n", store[6]);
    printf("Average: %f\n", store[7]);
    return 0;
}