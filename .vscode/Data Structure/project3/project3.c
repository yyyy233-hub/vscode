#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXSIZE 100   

typedef struct {
    int data[MAXSIZE];  
    int top;             
} SqStack;


void InitStack(SqStack *S) {
    S->top = -1;
}

int StackEmpty(SqStack S) {
    return (S.top == -1);
}

int StackFull(SqStack S) {
    return (S.top == MAXSIZE - 1);
}

int Push(SqStack *S, int e) {
    if (StackFull(*S)) return 0;  
    S->data[++S->top] = e;
    return 1;
}

int Pop(SqStack *S, int *e) {
    if (StackEmpty(*S)) return 0; 
    *e = S->data[S->top--];
    return 1;
}

int GetTop(SqStack S, int *e) {
    if (StackEmpty(S)) return 0;
    *e = S.data[S.top];
    return 1;
}

int StackLength(SqStack S) {
    return S.top + 1;
}

typedef struct {
    char data[MAXSIZE];
    int top;
} CharStack;

void InitCharStack(CharStack *S) { S->top = -1; }
int CharStackEmpty(CharStack S) { return S.top == -1; }
int CharPush(CharStack *S, char c) {
    if (S->top == MAXSIZE - 1) return 0;
    S->data[++S->top] = c;
    return 1;
}
int CharPop(CharStack *S, char *c) {
    if (CharStackEmpty(*S)) return 0;
    *c = S->data[S->top--];
    return 1;
}
int CharGetTop(CharStack S, char *c) {
    if (CharStackEmpty(S)) return 0;
    *c = S.data[S.top];
    return 1;
}

int Precedence(char op) {
    switch (op) {
        case '+': case '-': return 1;
        case '*': case '/': return 2;
        case '(': return 0;
        default: return -1;
    }
}

void InfixToPostfix(const char *infix, char *postfix) {
    CharStack S;
    InitCharStack(&S);
    int i = 0, j = 0;
    char ch, topOp;

    while (infix[i] != '\0') {
        ch = infix[i];

        if (isdigit(ch)) {
            while (isdigit(infix[i])) {
                postfix[j++] = infix[i++];
            }
            postfix[j++] = ' ';   
            i--;                 
        }
        else if (ch == '(') {
            CharPush(&S, ch);
        }
        else if (ch == ')') {
            while (!CharStackEmpty(S) && CharGetTop(S, &topOp) && topOp != '(') {
                CharPop(&S, &topOp);
                postfix[j++] = topOp;
                postfix[j++] = ' ';
            }
            if (!CharStackEmpty(S)) CharPop(&S, &topOp); 
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            while (!CharStackEmpty(S) && CharGetTop(S, &topOp) &&
                   Precedence(topOp) >= Precedence(ch)) {
                CharPop(&S, &topOp);
                postfix[j++] = topOp;
                postfix[j++] = ' ';
            }
            CharPush(&S, ch);
        }
        i++;
    }

    while (!CharStackEmpty(S)) {
        CharPop(&S, &topOp);
        postfix[j++] = topOp;
        postfix[j++] = ' ';
    }
    postfix[j] = '\0';  
}

int EvaluatePostfix(const char *postfix) {
    SqStack S;
    InitStack(&S);
    int i = 0, num, op1, op2;
    char ch;

    while (postfix[i] != '\0') {
        ch = postfix[i];

        if (isdigit(ch)) {
            num = 0;
            while (isdigit(postfix[i])) {
                num = num * 10 + (postfix[i] - '0');
                i++;
            }
            Push(&S, num);
            i--; 
        }
        else if (ch == ' ') {
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            if (!Pop(&S, &op2) || !Pop(&S, &op1)) {
                printf("错误：表达式非法\n");
                exit(1);
            }
            switch (ch) {
                case '+': Push(&S, op1 + op2); break;
                case '-': Push(&S, op1 - op2); break;
                case '*': Push(&S, op1 * op2); break;
                case '/':
                    if (op2 == 0) {
                        printf("错误：除数为零\n");
                        exit(1);
                    }
                    Push(&S, op1 / op2);
                    break;
            }
        }
        i++;
    }

    if (Pop(&S, &num)) {
        if (StackEmpty(S)) return num;
        else {
            printf("错误：表达式包含多余操作数\n");
            exit(1);
        }
    }
    return -1;
}

int main() {
    // 个人信息
    printf("姓名：高阳  学号：3123040133\n");
    SqStack stack;
    int e;
    InitStack(&stack);
    printf("\n栈已初始化，当前 %s\n", StackEmpty(stack) ? "为空" : "非空");

    printf("入栈：10, 20, 30\n");
    Push(&stack, 10);
    Push(&stack, 20);
    Push(&stack, 30);
    printf("当前栈长：%d\n", StackLength(stack));

    GetTop(stack, &e);
    printf("栈顶元素：%d\n", e);

    printf("出栈：");
    while (!StackEmpty(stack)) {
        Pop(&stack, &e);
        printf("%d ", e);
    }
    printf("\n出栈后栈空：%s\n\n", StackEmpty(stack) ? "是" : "否");

    char infix[] = "3+1*2-3+0+4/2+1*33";  
    char postfix[MAXSIZE * 2] = "";

    printf("中缀表达式：%s\n", infix);
    InfixToPostfix(infix, postfix);
    printf("后缀表达式：%s\n", postfix);

    int result = EvaluatePostfix(postfix);
    printf("后缀表达式求值结果：%d\n", result);

    char infix2[] = "(3+4)*5-6/2";
    char postfix2[MAXSIZE * 2] = "";
    printf("\n另一个中缀表达式：%s\n", infix2);
    InfixToPostfix(infix2, postfix2);
    printf("后缀表达式：%s\n", postfix2);
    printf("求值结果：%d\n", EvaluatePostfix(postfix2));

    return 0;
}