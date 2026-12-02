#include<stdio.h>
int verify(float avg)
{
    if (avg < 10)
    {
        printf("LOW\n");
    }
    else
    {
        printf("HIGH\n");
    }

}
    
    int main()
    {
        int counter,check;
        float store[8],sum,avg;
        for (counter = 0; counter <=5; counter++) {
            printf("Enter number:\n");
            scanf("%f", &store[counter]);
            sum = store[counter];
        }
        avg = sum / 6;

        store [6] = sum;
        store [7] = avg;
        printf("Sum: %f\n", store[6]);
        printf("Average: %f\n", store[7]);
        check = verify(avg);
        return 0;
}

