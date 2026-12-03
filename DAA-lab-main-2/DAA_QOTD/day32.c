// Program to find unique triplets whose sum is zero
#include <stdio.h>
#include <stdlib.h>

// Function to sort the array in ascending order
int compare(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

int main()
{
    int arr[] = {2, 0, 3, -2, -1, 0, 1};
    int n = 7;
    int i, left, right, sum;
    int found = 0;

    qsort(arr, n, sizeof(int), compare);

    for (i = 0; i < n - 2; i++)
    {
        if (i > 0 && arr[i] == arr[i - 1])
            continue;

        left = i + 1;
        right = n - 1;

        while (left < right)
        {
            sum = arr[i] + arr[left] + arr[right];

            if (sum == 0)
            {
                printf("%d %d %d\n", arr[i], arr[left], arr[right]);
                found = 1;

                while (left < right && arr[left] == arr[left + 1])
                    left++;

                while (left < right && arr[right] == arr[right - 1])
                    right--;

                left++;
                right--;
            }
            else if (sum < 0)
                left++;
            else
                right--;
        }
    }

    if (found == 0)
        printf("No triplets found");

    return 0;
}