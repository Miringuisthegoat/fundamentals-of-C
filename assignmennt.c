/*
Name: [Your Full Name]
Student ID: [Your Student ID]
Date: 27 November 2026
*/

#include <stdio.h>

#define NAME_LENGTH 50
#define MIN_SCORE 0.0f
#define MAX_SCORE 100.0f

/* Calculates the weighted course score from three assignments and a final exam. */
float calculateFinalScore(float assignment1, float assignment2,
                          float assignment3, float finalExam)
{
    return (assignment1 * 0.15f) + (assignment2 * 0.15f)
         + (assignment3 * 0.15f) + (finalExam * 0.55f);
}

/* Determines the letter grade using if-else if-else statements. */
char getLetterGrade(float finalScore)
{
    if (finalScore >= 90.0f)
    {
        return 'A';
    }
    else if (finalScore >= 80.0f)
    {
        return 'B';
    }
    else if (finalScore >= 70.0f)
    {
        return 'C';
    }
    else if (finalScore >= 60.0f)
    {
        return 'D';
    }
    else
    {
        return 'F';
    }
}

int main(void)
{
    char studentName[NAME_LENGTH];
    float assignment1;
    float assignment2;
    float assignment3;
    float finalExam;
    float finalScore;
    char letterGrade;

    printf("Enter the student's full name (single word): ");
    scanf("%49s", studentName);

    printf("Enter Assignment 1 score (0-100): ");
    scanf("%f", &assignment1);
    while (assignment1 < MIN_SCORE || assignment1 > MAX_SCORE)
    {
        printf("Invalid score. Enter a score from 0 to 100: ");
        scanf("%f", &assignment1);
    }

    printf("Enter Assignment 2 score (0-100): ");
    scanf("%f", &assignment2);
    while (assignment2 < MIN_SCORE || assignment2 > MAX_SCORE)
    {
        printf("Invalid score. Enter a score from 0 to 100: ");
        scanf("%f", &assignment2);
    }

    printf("Enter Assignment 3 score (0-100): ");
    scanf("%f", &assignment3);
    while (assignment3 < MIN_SCORE || assignment3 > MAX_SCORE)
    {
        printf("Invalid score. Enter a score from 0 to 100: ");
        scanf("%f", &assignment3);
    }

    printf("Enter the Final Exam score (0-100): ");
    scanf("%f", &finalExam);
    while (finalExam < MIN_SCORE || finalExam > MAX_SCORE)
    {
        printf("Invalid score. Enter a score from 0 to 100: ");
        scanf("%f", &finalExam);
    }

    finalScore = calculateFinalScore(assignment1, assignment2,
                                     assignment3, finalExam);
    letterGrade = getLetterGrade(finalScore);

    printf("\n========================================\n");
    printf("         STUDENT GRADE REPORT\n");
    printf("========================================\n");
    printf("Student Name   : %s\n", studentName);
    printf("Assignment 1   : %.2f\n", assignment1);
    printf("Assignment 2   : %.2f\n", assignment2);
    printf("Assignment 3   : %.2f\n", assignment3);
    printf("Final Exam     : %.2f\n", finalExam);
    printf("----------------------------------------\n");
    printf("Final Score    : %.2f\n", finalScore);
    printf("Letter Grade   : %c\n", letterGrade);
    printf("========================================\n");

    return 0;
}