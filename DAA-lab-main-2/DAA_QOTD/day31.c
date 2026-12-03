// Program to find all anagrams using sliding window
#include <stdio.h>
#include <string.h>

int main()
{
    char str[] = "cbaebabacd";
    char pat[] = "abc";

    int n = strlen(str);
    int m = strlen(pat);
    int count[256] = {0};
    int i, found = 0;

    if (m > n)
    {
        printf("No anagrams found");
        return 0;
    }

    for (i = 0; i < m; i++)
    {
        count[(unsigned char)pat[i]]++;
        count[(unsigned char)str[i]]--;
    }

    for (i = 0; i <= n - m; i++)
    {
        int j;

        for (j = 0; j < 256; j++)
        {
            if (count[j] != 0)
                break;
        }

        if (j == 256)
        {
            printf("%d ", i);
            found = 1;
        }

        if (i < n - m)
        {
            count[(unsigned char)str[i]]++;
            count[(unsigned char)str[i + m]]--;
        }
    }

    if (found == 0)
        printf("No anagrams found");

    return 0;
}