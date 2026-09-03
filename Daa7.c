#include <stdio.h>

int singleElement(int arr[], int n) {
    int low = 0, high = n - 1;

    while (low < high) {
        int mid = (low + high) / 2;

        if (mid % 2)
            mid--;

        if (arr[mid] == arr[mid + 1])
            low = mid + 2;
        else
            high = mid;
    }

    return arr[low];
}

int main() {
    int n;
    scanf("%d", &n);

    int arr[n];

    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("%d", singleElement(arr, n));

    return 0;
}