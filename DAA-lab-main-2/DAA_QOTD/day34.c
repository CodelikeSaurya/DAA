// Program to find square root of a number without using inbuilt functions

#include <stdio.h>

int main() {
    double num, low, high, mid;

    printf("Enter a number: ");
    scanf("%lf", &num);

    low = 0;
    high = (num > 1) ? num : 1;

    while(high - low > 0.000001) {

        mid = (low + high) / 2;

        if(mid * mid > num)
            high = mid;
        else
            low = mid;
    }

    printf("Square root = %.6lf", (low + high) / 2);

    return 0;
}