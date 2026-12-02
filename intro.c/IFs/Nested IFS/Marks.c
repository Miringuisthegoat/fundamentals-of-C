#include<stdio.h>
int main()
{
    int num1,num2,num3,num4,num5;
    int sum;
    float average;

    printf("Enter five numbers:\n");
    scanf("%d %d %d %d %d",&num1,&num2,&num3,&num4,&num5);

    sum=num1+num2+num3+num4+num5;

    average=(float)sum/5;

    printf("Entered numbers were: %d %d %d %d %d\n", num1, num2, num3, num4, num5);
    printf("Average of five numbers is: %.2f\n",average);
    if (average >= 80)
    {
        printf("You have passed the exam with an A\n");
    }
    else if (average >= 70)
    {
        printf("You have passed the exam with a B\n");
    }
    else if (average >= 60)
    {
        printf("You have passed the exam with a C\n");
    }
    else if (average >= 50)
    {
        printf("You have passed the exam with a D\n");
    }
    else
    {
        printf("You have failed the exam\n");
    }
    return 0;



}