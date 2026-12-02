#include<stdio.h>

int main()
{
    int mark;
    printf("Enter your mark\n");
    scanf("%d",&mark);
    if (mark >=40)
    {
        printf("You have passed the exam\n");
    }
    else
    {
        printf("You have failed the exam\n");
    }
    return 0;
}