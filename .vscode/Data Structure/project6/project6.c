#include <stdio.h>
#include <string.h>

typedef struct {
    char id[10];
    int weight;
    int parent;
    int lchild;
    int rchild;
} HTNode;

int main() {
    char name[] = "gaoyang";
    int weights[] = {3, 31, 23, 0, 40, 1, 33};
    int n = 7;
    int m = 2 * n - 1;
    HTNode ht[13];
    char codes[7][20];
    int i, j;

    for (i = 0; i < n; i++) {
        sprintf(ht[i].id, "%c(%d)", name[i], i);
        ht[i].weight = weights[i];
        ht[i].parent = -1;
        ht[i].lchild = -1;
        ht[i].rchild = -1;
    }

    for (i = n; i < m; i++) {
        int min1 = -1, min2 = -1;
        for (j = 0; j < i; j++) {
            if (ht[j].parent == -1) {
                if (min1 == -1 || ht[j].weight < ht[min1].weight) {
                    min2 = min1;
                    min1 = j;
                } else if (min2 == -1 || ht[j].weight < ht[min2].weight) {
                    min2 = j;
                }
            }
        }
        ht[min1].parent = i;
        ht[min2].parent = i;
        ht[i].lchild = min1;
        ht[i].rchild = min2;
        ht[i].weight = ht[min1].weight + ht[min2].weight;
        ht[i].parent = -1;
        ht[i].id[0] = '\0';
    }

    for (i = 0; i < n; i++) {
        int cur = i;
        int code_len = 0;
        char temp[20];
        while (ht[cur].parent != -1) {
            int p = ht[cur].parent;
            if (ht[p].lchild == cur)
                temp[code_len++] = '0';
            else
                temp[code_len++] = '1';
            cur = p;
        }
        temp[code_len] = '\0';
        for (j = 0; j < code_len; j++)
            codes[i][j] = temp[code_len - 1 - j];
        codes[i][code_len] = '\0';
    }

    int wpl = 0;
    for (i = 0; i < n; i++) {
        int depth = 0;
        int cur = i;
        while (ht[cur].parent != -1) {
            depth++;
            cur = ht[cur].parent;
        }
        wpl += ht[i].weight * depth;
    }

    printf("叶子节点（字符标识, 权值）:\n");
    for (i = 0; i < n; i++)
        printf("  %s: %d\n", ht[i].id, ht[i].weight);

    printf("\n各字符的哈夫曼编码（左0右1）:\n");
    for (i = 0; i < n; i++)
        printf("  '%c' (权值%2d) -> 编码: %s\n", name[i], weights[i], codes[i]);

    printf("\n带权路径长度 WPL = %d\n", wpl);

    return 0;
}
