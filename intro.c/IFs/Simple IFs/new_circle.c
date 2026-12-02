#include<stdio.h>

int main()
{
    int fno,sno;
    printf("Enter first number\n");
    scanf("%d",&fno);
    printf("Enter second number\n");
    scanf("%d",&sno);
    if (fno > sno)
    {
        printf("The larger number is %d\n", fno);
    }
    else
    {
        printf("The larger number is %d\n", sno);
    }
    return 0;

}