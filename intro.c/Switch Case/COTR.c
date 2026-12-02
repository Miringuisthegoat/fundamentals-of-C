#include<stdio.h>
int main()
{
    char colour;
    printf("Enter first letter of colours of the rainbow: ");
    scanf("%c",&colour);
    switch (colour)
    {
        case 'R':
        printf("Red");
        break;
        case 'O':
        printf("Yellow");
        break;
        case 'Y':
        printf("Yellow");
        break;
        case 'G':
        printf("Green");
        break;
        case 'B':
        printf("Blue");
        break;
        case 'I':
        printf("Indigo");
        break;
        case 'V':
        printf("Violet");
        break;
    
       default:
        printf("Go back to school and learn your colours.");
        break;
    }
}