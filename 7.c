#include <stdio.h>
#include <ctype.h>

#define MAX 100

int isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^');
}

int isMatch(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/' || op == '%') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

int isValid(char expr[]) {
    char stack[MAX];
    int top = -1;
    int needOperand = 1;

    for (int i = 0; expr[i] != '\0'; i++) {
        char c = expr[i];

        if (isalnum((unsigned char)c)) {
            if (!needOperand) return 0;
            needOperand = 0;
        } else if (c == '(' || c == '{' || c == '[') {
            if (!needOperand) return 0;
            stack[++top] = c;
            needOperand = 1;
        } else if (c == ')' || c == '}' || c == ']') {
            if (needOperand || top == -1 || !isMatch(stack[top--], c)) {
                return 0;
            }
            needOperand = 0;
        } else if (isOperator(c)) {
            if (needOperand) return 0;
            needOperand = 1;
        } else {
            return 0;
        }
    }

    return (!needOperand && top == -1);
}

void toPostfix(char infix[], char postfix[]) {
    char stack[MAX];
    int top = -1, k = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];

        if (isalnum((unsigned char)c)) {
            postfix[k++] = c;
        } else if (c == '(' || c == '{' || c == '[') {
            stack[++top] = c;
        } else if (c == ')' || c == '}' || c == ']') {
            while (top != -1 && stack[top] != '(' && stack[top] != '{' && stack[top] != '[') {
                postfix[k++] = stack[top--];
            }
            top--;
        } else if (isOperator(c)) {
            while (top != -1 && isOperator(stack[top]) &&
                   (precedence(stack[top]) > precedence(c) ||
                   (precedence(stack[top]) == precedence(c) && c != '^'))) {
                postfix[k++] = stack[top--];
            }
            stack[++top] = c;
        }
    }

    while (top != -1) {
        postfix[k++] = stack[top--];
    }
    postfix[k] = '\0';
}

int main() {
    char infix[MAX], postfix[MAX];

    printf("Enter Infix Expression: ");
    scanf("%99s", infix);

    printf("--- Validation ---\n");
    if (!isValid(infix)) {
        printf("Invalid Infix Expression! Check operator syntax or bracket matching.\n");
        return 0;
    }

    toPostfix(infix, postfix);
    printf("Syntax Status: VALID\n");
    printf("Postfix Expression: %s\n", postfix);

    return 0;
}

