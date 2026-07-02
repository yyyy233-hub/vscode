#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct DNode {
    int data;               
    struct DNode *prior;    
    struct DNode *next;     
} DNode, *DLinkList;

void InitList(DLinkList *L) {
    *L = (DNode *)malloc(sizeof(DNode));
    if (*L == NULL) {
        printf("初始化失败，内存不足！\n");
        exit(1);
    }
    (*L)->prior = NULL;
    (*L)->next = NULL;
}

int ListLength(DLinkList L) {
    int length = 0;
    DNode *p = L->next;  
    while (p) {
        length++;
        p = p->next;
    }
    return length;
}


int GetElem(DLinkList L, int i, int *e) {
    if (i < 1 || i > ListLength(L)) return 0; 
    DNode *p = L->next;
    int j = 1;
    while (p && j < i) {
        p = p->next;
        j++;
    }
    if (!p) return 0;
    *e = p->data;
    return 1;
}

int LocateElem(DLinkList L, int e) {
    DNode *p = L->next;
    int pos = 1;
    while (p) {
        if (p->data == e) return pos;
        p = p->next;
        pos++;
    }
    return 0;
}


int ListInsert(DLinkList L, int i, int e) {
    if (i < 1 || i > ListLength(L) + 1) return 0; 
    DNode *p = L;
    int j = 0;
    while (p && j < i - 1) {
        p = p->next;
        j++;
    }
    if (!p) return 0;

    DNode *s = (DNode *)malloc(sizeof(DNode));
    if (!s) return 0;
    s->data = e;

    s->next = p->next;
    s->prior = p;
    if (p->next) p->next->prior = s;  
    p->next = s;
    return 1;
}

int ListDelete(DLinkList L, int i, int *e) {
    if (i < 1 || i > ListLength(L)) return 0;
    DNode *p = L;
    int j = 0;
      while (p && j < i - 1) {
        p = p->next;
        j++;
    }
    if (!p || !p->next) return 0;

    DNode *q = p->next;  
    *e = q->data;

    p->next = q->next;
    if (q->next) q->next->prior = p;
    free(q);
    return 1;
}

void PrintList(DLinkList L) {
    DNode *p = L->next;
    if (!p) {
        printf("链表为空。\n");
        return;
    }
    printf("正向：");
    while (p) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}


void PrintListReverse(DLinkList L) {
    if (!L->next) {
        printf("链表为空。\n");
        return;
    }

    DNode *tail = L->next;
    while (tail->next) tail = tail->next;

    printf("反向：");
    while (tail != L) {  
        printf("%d ", tail->data);
        tail = tail->prior;
    }
    printf("\n");
}

void DestroyList(DLinkList *L) {
    DNode *p = *L;
    DNode *q;
    while (p) {
        q = p->next;
        free(p);
        p = q;
    }
    *L = NULL;
}

int main() {
    DLinkList L;
    int e, pos;

    InitList(&L);
    printf("双链表已初始化。\n");

    ListInsert(L, 1, 31);  
    ListInsert(L, 2, 23);
    ListInsert(L, 1, 1);   
    ListInsert(L, 4, 28);  
    printf("\n插入元素 31, 23, 1, 28 后：\n");
    PrintList(L);
    PrintListReverse(L);

  
    printf("\n表长：%d\n", ListLength(L));

   
    pos = 2;
    if (GetElem(L, pos, &e))
        printf("第 %d 个元素的值：%d\n", pos, e);
    else
        printf("位置 %d 不存在！\n", pos);


    e = 23;
    int loc = LocateElem(L, e);
    if (loc)
        printf("元素 %d 的位置是：%d\n", e, loc);
    else
        printf("元素 %d 未找到。\n", e);

    if (ListDelete(L, 3, &e))
        printf("\n删除第 3 个元素（值为 %d）后：\n", e);
    PrintList(L);
    PrintListReverse(L);

    printf("\n表长：%d\n", ListLength(L));

    DestroyList(&L);
    printf("链表已销毁。\n");

    return 0;
}