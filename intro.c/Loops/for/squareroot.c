#include <stdio.h>
#include <math.h> // Required for the sqrt() function

int main() {
    double number = 256.0;
    int counter;

    for (counter = 0; counter < 4; counter++) {
        // Print the current number as an integer
        printf("%.0f", number);
        
        // Add a comma and space except for the last number
        if (counter < 3) {
            printf(", ");
        }
        
        // Calculate the square root for the next iteration
        number = sqrt(number);
    }
    
    printf("\n");
    return 0;
}