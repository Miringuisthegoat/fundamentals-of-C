#include <stdio.h>

int main() {
    double r;
    double area;
    double circumference;
    float pi = (3.142);

    printf("Enter value for radius\n");
    scanf("%lf", &r);

    area = pi * r * r;
    circumference = 2 * pi * r;

    printf("The Area is %lf\n", area);
    printf("The Circumference is %lf\n", circumference);

    return 0;
}
