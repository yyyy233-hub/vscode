#include <stdio.h>
#include <stdlib.h>   
#include <windows.h>

#define MaxSize 50    

typedef char ElemType;  

typedef struct {
    ElemType data[MaxSize];  
    int length;              
} SqList;

void InitList(SqList **L);                      
void DestroyList(SqList **L);                   
int ListEmpty(SqList *L);                       
int ListLength(SqList *L);                      
void DispList(SqList *L);                       
int GetElem(SqList *L, int i, ElemType *e);   
int LocateElem(SqList *L, ElemType e);          
int ListInsert(SqList *L, int i, ElemType e);  
int ListDelete(SqList *L, int i, ElemType *e);  
void CreateListFromArray(SqList **L, ElemType a[], int n); 

int main() {
    SqList *L = NULL;
    int choice, pos, ret;
    ElemType e;
    ElemType arr[] = {'A', 'B', 'C', 'D', 'E'};  

    CreateListFromArray(&L, arr, 5);

    printf("======== 顺序表演示程序 ========\n");
    printf("当前顺序表内容：");
    DispList(L);

    do {
        printf("\n--- 顺序表九大运算菜单 ---\n");
        printf(" 1. 初始化空表\n");
        printf(" 2. 销毁表\n");
        printf(" 3. 判断表是否为空\n");
        printf(" 4. 求表长度\n");
        printf(" 5. 输出表内容\n");
        printf(" 6. 按位置查找（取值）\n");
        printf(" 7. 按值查找（返回位置）\n");
        printf(" 8. 插入元素\n");
        printf(" 9. 删除元素\n");
        printf(" 0. 退出\n");
        printf("请选择操作：");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                DestroyList(&L);      
                InitList(&L);
                printf("> 已初始化空表。\n");
                break;
            case 2:
                DestroyList(&L);
                printf("> 顺序表已销毁（内存已释放）。\n");
                L = NULL;
                break;
            case 3:
                if (ListEmpty(L))
                    printf("> 顺序表为空。\n");
                else
                    printf("> 顺序表非空。\n");
                break;
            case 4:
                printf("> 当前顺序表长度 = %d\n", ListLength(L));
                break;
            case 5:
                printf("> ");
                DispList(L);
                break;
            case 6:
                printf("请输入要查找的位置（1 ~ %d）：", ListLength(L));
                scanf("%d", &pos);
                getchar();
                ret = GetElem(L, pos, &e);
                if (ret == 1)
                    printf("> 第 %d 个元素是：%c\n", pos, e);
                else
                    printf("> 查找失败，位置非法！\n");
                break;
            case 7:
                printf("请输入要查找的元素值（单个字符）：");
                scanf("%c", &e);
                getchar();
                pos = LocateElem(L, e);
                if (pos == 0)
                    printf("> 未找到元素 '%c'\n", e);
                else
                    printf("> 元素 '%c' 的位置是：%d\n", e, pos);
                break;
            case 8:
                printf("请输入插入位置（1 ~ %d）：", ListLength(L) + 1);
                scanf("%d", &pos);
                getchar();
                printf("请输入要插入的元素值（单个字符）：");
                scanf("%c", &e);
                getchar();
                ret = ListInsert(L, pos, e);
                if (ret == 1) {
                    printf("> 插入成功！当前顺序表：");
                    DispList(L);
                } else {
                    printf("> 插入失败！位置非法或表已满。\n");
                }
                break;
            case 9:
                printf("请输入删除位置（1 ~ %d）：", ListLength(L));
                scanf("%d", &pos);
                getchar();
                ret = ListDelete(L, pos, &e);
                if (ret == 1) {
                    printf("> 删除成功！被删除的元素是：%c\n", e);
                    printf("> 当前顺序表：");
                    DispList(L);
                } else {
                    printf("> 删除失败！位置非法或表为空。\n");
                }
                break;
            case 0:
                printf("程序结束，谢谢使用！\n");
                break;
            default:
                printf("无效选择，请重新输入。\n");
        }
    } while (choice != 0);

    DestroyList(&L);
    return 0;
}


void InitList(SqList **L) {
    *L = (SqList *)malloc(sizeof(SqList));
    if (*L == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    (*L)->length = 0;
}

void DestroyList(SqList **L) {
    if (*L != NULL) {
        free(*L);
        *L = NULL;
    }
}

int ListEmpty(SqList *L) {
    return (L == NULL || L->length == 0);
}

int ListLength(SqList *L) {
    if (L == NULL) return 0;
    return L->length;
}

void DispList(SqList *L) {
    if (ListEmpty(L)) {
        printf("空表\n");
        return;
    }
    for (int i = 0; i < L->length; i++) {
        printf("%c ", L->data[i]);
    }
    printf("\n");
}

int GetElem(SqList *L, int i, ElemType *e) {
    if (L == NULL || i < 1 || i > L->length)
        return 0;  
    *e = L->data[i - 1];
    return 1;      
}

int LocateElem(SqList *L, ElemType e) {
    if (L == NULL) return 0;
    for (int i = 0; i < L->length; i++) {
        if (L->data[i] == e)
            return i + 1;   
    }
    return 0;
}

int ListInsert(SqList *L, int i, ElemType e) {
    if (L == NULL) return 0;
    if (L->length >= MaxSize) return 0;     
    if (i < 1 || i > L->length + 1) return 0; 

    for (int j = L->length; j >= i; j--) {
        L->data[j] = L->data[j - 1];
    }
    L->data[i - 1] = e;
    L->length++;
    return 1;
}

int ListDelete(SqList *L, int i, ElemType *e) {
    if (L == NULL) return 0;
    if (i < 1 || i > L->length) return 0;   

    *e = L->data[i - 1];
    for (int j = i; j < L->length; j++) {
        L->data[j - 1] = L->data[j];
    }
    L->length--;
    return 1;
}

void CreateListFromArray(SqList **L, ElemType a[], int n) {
    InitList(L);
    for (int i = 0; i < n && i < MaxSize; i++) {
        (*L)->data[i] = a[i];
    }
    (*L)->length = n;
}