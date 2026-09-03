/*#include <stdio.h>

int main() {
    int n;
    printf("Enter the value of n: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // starting letter for row i is 'A' + i
            // each column adds j more
            char ch = 'A' + i + j;
            printf("%c ", ch);
        }
        printf("\n");
    }

    return 0;
}*/

/*#include <stdio.h>

int main() {
    int n, i, j;

    printf("Enter n: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%c ", 'A' + i + j);
        }
        printf("\n");
    }

    return 0;
}

#include <stdio.h>

int main() {
    int n;

    printf("Enter n: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%c ", 'A' + i + j);
        }
        printf("\n");
    }

    return 0;
}

#include <stdio.h>

int main() {
    int n = 4;   // fixed value

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            char ch = 'A' + i + j;
            printf("%c ", ch);
        }
        printf("\n");
    }

    return 0;
}*/


#include <stdio.h>

int main() {
    int n;

    printf("Enter value of n: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            char ch = 'A' + i + j;
            printf("%c ", ch);
        }
        printf("\n");
    }

    return 0;
}