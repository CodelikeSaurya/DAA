//Write a program using a while loop that repeatedly asks the user to enter the password and stops only when the correct password is entered. Finally, display "Login successful!".

#include <stdio.h>
#include <string.h>

int main() {
    char password[20];

    while (1) {
        printf("Enter password: ");
        scanf("%s", password);

        if (strcmp(password, "python123") == 0) {
            printf("Login successful!\n");
            break;
        } else {
            printf("Incorrect password. Try again.\n");
        }
    }

    return 0;
}