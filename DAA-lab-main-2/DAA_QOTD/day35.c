// Program to find the third maximum distinct number in an array

#include <stdio.h>
#include <limits.h>

int main() {
    int n, i, x;

    long long first = LLONG_MIN;
    long long second = LLONG_MIN;
    long long third = LLONG_MIN;

    printf("Enter size of array: ");
    scanf("%d", &n);

    printf("Enter array elements: ");

    for(i = 0; i < n; i++) {
        scanf("%d", &x);

        // Skip duplicate elements
        if(x == first || x == second || x == third)
            continue;

        if(x > first) {
            third = second;
            second = first;
            first = x;
        }
        else if(x > second) {
            third = second;
            second = x;
        }
        else if(x > third) {
            third = x;
        }
    }

    if(third == LLONG_MIN)
        printf("Third maximum does not exist");
    else
        printf("Third maximum = %lld", third);

    return 0;
}