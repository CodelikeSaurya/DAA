// Program to remove the N-th node from the end of a linked list

#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// Function to remove the N-th node from the end
struct Node* removeNth(struct Node* head, int n) {
    struct Node* dummy = (struct Node*)malloc(sizeof(struct Node));
    dummy->data = 0;
    dummy->next = head;

    struct Node* slow = dummy;
    struct Node* fast = dummy;

    int i;

    for(i = 0; i <= n; i++) {
        fast = fast->next;
    }

    while(fast != NULL) {
        slow = slow->next;
        fast = fast->next;
    }

    struct Node* temp = slow->next;
    slow->next = temp->next;
    free(temp);

    struct Node* newHead = dummy->next;
    free(dummy);

    return newHead;
}

int main() {
    struct Node *head = NULL, *temp, *newNode;
    int n, size, i, val;

    printf("Enter number of nodes: ");
    scanf("%d", &size);

    for(i = 0; i < size; i++) {
        scanf("%d", &val);

        newNode = (struct Node*)malloc(sizeof(struct Node));
        newNode->data = val;
        newNode->next = NULL;

        if(head == NULL) {
            head = newNode;
            temp = head;
        } else {
            temp->next = newNode;
            temp = newNode;
        }
    }

    printf("Enter N: ");
    scanf("%d", &n);

    head = removeNth(head, n);

    printf("Updated list: ");

    temp = head;
    while(temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    return 0;
}