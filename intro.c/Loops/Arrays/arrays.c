#include<stdio.h>
int main()
{
    float store[6],sum,average;
    printf("Enter 4 numbers:\n");
    scanf("%f %f %f %f",&store[0],&store[1],&store[2],&store[3]);

    sum=store[0]+store[1]+store[2]+store[3];
    average=sum/4;

    store[4]=sum;
    store[5]=average;

    printf("Sum: %f\n", sum);
    printf("Average: %f\n", average);

    return 0;

}