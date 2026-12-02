#include<stdio.h>
int getArea(int x, int y)
{
    int result;
    result = x * y;
    return result;
}
int getPerimeter(int x, int y)
{
    int result;
    result = 2 * (x + y);
    return result;
}
int main()
{
    int length, width;
    printf("Enter the length of the rectangle: ");
    scanf("%d", &length);
    printf("Enter the width of the rectangle: ");
    scanf("%d", &width);

    int area = getArea(length, width);
    int perimeter = getPerimeter(length, width);

    printf("Area of the rectangle: %d\n", area);
    printf("Perimeter of the rectangle: %d\n", perimeter);

    return 0;
}
