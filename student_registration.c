#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    char name[50], name2[50], studentNo[50];
    char upper[50], lower[50], reversed[50], username[120];
    int vowels = 0, consonants = 0, len, i, j;

    printf("Enter student's full name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; 

    len = strlen(name);
    printf("\nTotal characters: %d\n", len);

    for (i = 0; i < len; i++)
    {
        if (isalpha(name[i]))
        {
            char c = tolower(name[i]);
             if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u')
                vowels++;
            else
                consonants++;
        }
    }
    
    printf("vowels: %d\nconsonants: %d\n", vowels, consonants);

    for (i = 0; i < len; i++)
    {
        upper[i] = toupper(name[i]);
        lower[i] = tolower(name[i]);
    }
    upper[len] = '\0';
    lower[len] = '\0';
    printf("Uppercase: %s\nLowercase: %s\n", upper, lower);

    for (i = 0; i < len; i++)
           reversed[i] = name[len - 1 - i];
    reversed[len] = '\0';
    printf("Reversed: %s\n", reversed);

    printf("Enter student's number: ");
    fgets(studentNo, sizeof(studentNo), stdin); 
    studentNo[strcspn(studentNo, "\n")] = 0;

    char digits[4] = "";
    for (i = 0, j = 0;studentNo[i] != '\0' && j < 3; i++)
    {
        if (isdigit(studentNo[i]))
            digits[j++] = studentNo[i];
    }
    digits[j] = '\0';

    char *surname = strrchr(lower, ' ');
    surname = (surname != NULL) ? surname + 1 : lower;

    sprintf(username, "%c%s%s", lower[0], digits, surname);
    printf("Username: %s\n", username);

    printf("\nEnter second student's name: ");
    fgets(name2, sizeof(name2), stdin);
    name2[strcspn(name2, "\n")] = 0;

    if (strcmp(name, name2) == 0)
        printf("The names are the same.\n");
    else
        printf("The names are different.\n");

    char lower2[50];
    for (i = 0;name2[i] != '\0'; i++)
        lower2[i] = tolower(name2[i]);
    lower2[i] = '\0';

    if (strcmp(lower, lower2) == 0)
        printf("The names are the same (case-insensitive).\n");
    else
        printf("The names are different (case-insensitive).\n");


    return 0;
}