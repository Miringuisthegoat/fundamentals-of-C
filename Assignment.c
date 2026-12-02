/*
Name: Benjamin Miring'u Ndung'u
Student ID:26-3634
Date: 20 November 2026
*/

#include <stdio.h>

//Functions

//Calculates the total score from assignments and final exam
float calculateFinalScore(float assignment1, float assignment2,
                          float assignment3, float finalExam)
{
    return (assignment1 * 0.15f) + (assignment2 * 0.15f)
         + (assignment3 * 0.15f) + (finalExam * 0.55f);
}

//finding latter grade of students based on score range 

int getLetterGrade(float finalScore)
{
    if (finalScore >= 90.0)
        return 'A';
    else if (finalScore >= 80.0)
        return 'B';
    else if (finalScore >= 70.0)
        return 'C';
    else if (finalScore >= 60.0)
        return 'D';
    else
        return 'F';
}

// Function to ensure that 

//Inputs
int main()
{
char studentName[50];
float assignment1;
float assignment2;
float assignment3;
float finalExam;
float finalScore;
char letterGrade;

printf("Enter the student's full name (single word): ");
scanf("%49s", studentName);

printf("Enter Assignment 1 score: ");
scanf("%f", &assignment1);

printf("Enter Assignment 2 score: ");
scanf("%f", &assignment2);

printf("Enter Assignment 3 score: ");
scanf("%f", &assignment3);

printf("Enter Final Exam score: ");
scanf("%f", &finalExam);

finalScore = calculateFinalScore(assignment1, assignment2, assignment3, finalExam);
letterGrade = getLetterGrade(finalScore);

//Output 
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