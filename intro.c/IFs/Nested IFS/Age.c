#include<stdio.h>
int main()
{
    int age;

    printf("Enter your Age:\n");
    scanf("%d",&age);

    if (age >= 60)
    {
        printf("You are an Elder\n");
    }
    else if (age >= 40)
    {
        printf("You are Middle-aged\n");
    }
    else if (age >= 30)
    {
        printf("You are a Youth\n");
    }
    else if (age >= 18)
    {
        printf("You are a Gen Z\n");
    }
    else if (age >= 13)
    {
        printf("You are a Teenager\n");
    }
   
    else
    {
        printf("You are a child\n");
    }
    return 0;

}