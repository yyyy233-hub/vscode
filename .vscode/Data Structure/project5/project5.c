#include <stdio.h>
#include <stdlib.h>

typedef struct BTNode {
    char data;
    struct BTNode *lchild, *rchild;
} BTNode;

void CreateBTree(BTNode **b, char *str) {
    BTNode *St[100], *p;    
    int top = -1, k, j = 0;
    char ch;
    *b = NULL;
    ch = str[j];
    while (ch != '\0') {
        switch (ch) {
            case '(':
                top++;
                St[top] = p;   
                k = 1;          
                break;
            case ')':
                top--;         
                break;
            case ',':
                k = 2;        
                break;
            default:           
                p = (BTNode *)malloc(sizeof(BTNode));
                p->data = ch;
                p->lchild = p->rchild = NULL;
                if (*b == NULL) 
                    *b = p;
                else {
                    if (k == 1)
                        St[top]->lchild = p;
                    else if (k == 2)
                        St[top]->rchild = p;
                }
        }
        j++;
        ch = str[j];
    }
}

void PreOrder(BTNode *b) {
    if (b != NULL) {
        printf("%c ", b->data);
        PreOrder(b->lchild);
        PreOrder(b->rchild);
    }
}

void InOrder(BTNode *b) {
    if (b != NULL) {
        InOrder(b->lchild);
        printf("%c ", b->data);
        InOrder(b->rchild);
    }
}

void PostOrder(BTNode *b) {
    if (b != NULL) {
        PostOrder(b->lchild);
        PostOrder(b->rchild);
        printf("%c ", b->data);
    }
}

void DestroyBTree(BTNode *b) {
    if (b != NULL) {
        DestroyBTree(b->lchild);
        DestroyBTree(b->rchild);
        free(b);
    }
}

int main() {
    BTNode *root;
    char *expr = "y(a(g,o),n(a,g))";  
    CreateBTree(&root, expr);

    printf("前序遍历: ");
    PreOrder(root);
    printf("\n");

    printf("中序遍历: ");
    InOrder(root);
    printf("\n");

    printf("后序遍历: ");
    PostOrder(root);
    printf("\n");

    DestroyBTree(root);
    return 0;
}
