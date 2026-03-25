#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// -------- STACK STRUCTURES --------
typedef struct {
    char data[MAX][MAX];
    int top;
} Stack;

// -------- STACK FUNCTIONS --------
void push(Stack *s, char *str) {
    if (s->top == MAX - 1) {
        printf("Stack Overflow!\n");
        return;
    }
    strcpy(s->data[++s->top], str);
}

char* pop(Stack *s) {
    if (s->top == -1) {
        return NULL;
    }
    return s->data[s->top--];
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

// -------- MAIN APPLICATION --------
int main() {
    Stack undoStack, redoStack;
    undoStack.top = -1;
    redoStack.top = -1;

    char currentText[MAX] = "";
    int choice;
    char temp[MAX];

    while (1) {
        printf("\n---------------------------\n");
        printf("   SIMPLE TEXT EDITOR\n");
        printf("---------------------------\n");
        printf("Current Text: \"%s\"\n", currentText);
        printf("\n1. Type Text");
        printf("\n2. Undo");
        printf("\n3. Redo");
        printf("\n4. Exit");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);
        getchar(); // to clear input buffer

        switch (choice) {
            case 1:
                printf("Enter text to add: ");
                fgets(temp, MAX, stdin);
                temp[strcspn(temp, "\n")] = 0; // remove newline

                push(&undoStack, currentText); // save state
                strcat(currentText, temp);     // add text
                redoStack.top = -1;            // clear redo stack
                break;

            case 2:
                if (isEmpty(&undoStack)) {
                    printf("Nothing to undo!\n");
                } else {
                    push(&redoStack, currentText);
                    strcpy(currentText, pop(&undoStack));
                }
                break;

            case 3:
                if (isEmpty(&redoStack)) {
                    printf("Nothing to redo!\n");
                } else {
                    push(&undoStack, currentText);
                    strcpy(currentText, pop(&redoStack));
                }
                break;

            case 4:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}