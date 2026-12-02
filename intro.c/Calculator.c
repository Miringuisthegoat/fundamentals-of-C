#include <stdio.h>

int main() {
    double num1, num2;
    char op;

    // 1. Prompt user to enter two numbers[cite: 2]
    printf("Enter first number: ");
    scanf("%lf", &num1);

    printf("Enter second number: ");
    scanf("%lf", &num2);

    // 2. Prompt user to enter an operator[cite: 2]
    // Note: space before %c consumes lingering newline/whitespace characters
    printf("Enter an operator (+, -, *, /, %%): ");
    scanf(" %c", &op);

    // 3. Use switch statement for processing operations[cite: 2]
    switch (op) {
        case '+':
            printf("%.2lf + %.2lf = %.2lf\n", num1, num2, num1 + num2);
            break;

        case '-':
            printf("%.2lf - %.2lf = %.2lf\n", num1, num2, num1 - num2);
            break;

        case '*':
            printf("%.2lf * %.2lf = %.2lf\n", num1, num2, num1 * num2);
            break;

        case '/':
            // 4. Handle division by zero[cite: 2]
            if (num2 == 0) {
                printf("Error: Division by zero is not allowed!\n");
            } else {
                printf("%.2lf / %.2lf = %.2lf\n", num1, num2, num1 / num2);
            }
            break;

        case '%':
            // 4. Handle modulo by zero & requirement for integers[cite: 2]
            if ((int)num2 == 0) {
                printf("Error: Modulo by zero is not allowed!\n");
            } else {
                printf("%d %% %d = %d\n", (int)num1, (int)num2, (int)num1 % (int)num2);
            }
            break;

        default:
            printf("Error: Invalid operator! Please enter one of (+, -, *, /, %%).\n");
            break;
    }

    return 0;
}