#include<stdio.h>
int main()
{
    char grade;
    printf("Enter your grade: ");
    scanf("%c",&grade);
    switch (grade)
    {
        case 'A':
        printf("Your mark is between 70-100");
        break;
        case 'B':
        printf("Your mark is between 60-69");
        break;
        case 'C':
        printf("Your mark is between 50-59");
        break;
        case 'D':
        printf("Your mark is between 40-49");
        break;
        case 'F':
        printf("Your mark is between 0-39");
        break;
        
       default:
        printf("Invalid grade entered.");
        break;
    }
}