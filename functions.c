#include<stdio.h>
int get_square(int a) {
    return a * a;
}
int getcube(int a) {
    return a * a * a;
}
int main() {
    int num;
    printf("Enter a number: ");
    scanf("%d", &num);
    printf("Square of %d is %d\n", num, get_square(num));
    printf("Cube of %d is %d\n", num, getcube(num));
    return 0;
} 