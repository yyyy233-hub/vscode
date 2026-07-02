#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct QueueNode {
    char patient_id[20];
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
    int size;
} LinkQueue;

void InitQueue(LinkQueue *q) {
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
}

int IsEmpty(LinkQueue *q) {
    return (q->front == NULL);
}

void Enqueue(LinkQueue *q, const char *patient_id) {
    QueueNode *new_node = (QueueNode *)malloc(sizeof(QueueNode));
    if (new_node == NULL) {
        printf("内存分配失败！\n");
        return;
    }
    strcpy(new_node->patient_id, patient_id);
    new_node->next = NULL;

    if (IsEmpty(q)) {
        q->front = new_node;
        q->rear = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = new_node;
    }
    q->size++;
    printf("病历号 %s 已加入队列。\n", patient_id);
}

int Dequeue(LinkQueue *q, char *patient_id_out) {
    if (IsEmpty(q)) {
        printf("当前没有病人在排队！\n");
        return 0;
    }

    QueueNode *temp = q->front;
    strcpy(patient_id_out, temp->patient_id);
    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp);
    q->size--;
    return 1;
}

void ViewQueue(LinkQueue *q) {
    if (IsEmpty(q)) {
        printf("当前排队队列为空，没有病人等待。\n");
        return;
    }

    printf("当前排队队列（共 %d 人）：\n", q->size);
    printf("  ----------------------------------\n");
    printf("  队首 -->\n");

    QueueNode *p = q->front;
    int index = 1;
    while (p != NULL) {
        if (index == 1) {
            printf("  %2d. %s  <-- 即将就诊\n", index, p->patient_id);
        } else {
            printf("  %2d. %s\n", index, p->patient_id);
        }
        p = p->next;
        index++;
    }

    printf("  <-- 队尾\n");
    printf("  ----------------------------------\n");
}

void TreatAllAndExit(LinkQueue *q) {
    if (IsEmpty(q)) {
        printf("当前没有病人在排队，程序退出。\n");
        return;
    }

    printf("\n不再接收新病人，以下病人依次就诊：\n");
    printf("  ----------------------------------\n");
    printf("      就 诊 顺 序 表\n");
    printf("  ----------------------------------\n");

    int index = 1;
    QueueNode *p = q->front;
    while (p != NULL) {
        printf("  %2d. 病历号：%s\n", index, p->patient_id);
        p = p->next;
        index++;
    }
    printf("  ----------------------------------\n");

    printf("\n开始依次就诊...\n");
    char patient_id[20];
    int count = 0;
    while (!IsEmpty(q)) {
        Dequeue(q, patient_id);
        count++;
        printf("第 %d 位：病历号 %s 进入诊室就诊。\n", count, patient_id);
    }
    printf("所有病人已就诊完毕，程序退出。\n");
}

void DestroyQueue(LinkQueue *q) {
    while (!IsEmpty(q)) {
        QueueNode *temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
    q->rear = NULL;
    q->size = 0;
}

void ShowMenu() {
    printf("\n");
    printf("  ----------------------------------\n");
    printf("    医院病人排队模拟系统\n");
    printf("  ----------------------------------\n");
    printf("  1. 排队    -- 输入病历号加入队列\n");
    printf("  2. 就诊    -- 队首病人进入诊室\n");
    printf("  3. 查看排队-- 显示所有排队病人\n");
    printf("  4. 不再排队-- 依次就诊并退出\n");
    printf("  5. 下班    -- 退出运行\n");
    printf("  ----------------------------------\n");
}

int main() {
    LinkQueue queue;
    InitQueue(&queue);
    int choice;
    char patient_id[20];

    ShowMenu();

    while (1) {
        printf("请输入选项（1-5）：");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("请输入病历号（空行回车结束）：\n");
                while (1) {
                    printf("  > ");
                    fgets(patient_id, sizeof(patient_id), stdin);
                    if (patient_id[0] == '\n') {
                        break;
                    }
                    patient_id[strcspn(patient_id, "\n")] = '\0';
                    if (strlen(patient_id) == 0) {
                        break;
                    }
                    Enqueue(&queue, patient_id);
                }
                printf("排队录入结束。\n");
                break;

            case 2:
                if (Dequeue(&queue, patient_id)) {
                    printf("病历号 %s 进入诊室就诊，当前还有 %d 人在排队。\n", patient_id, queue.size);
                }
                break;

            case 3:
                ViewQueue(&queue);
                break;

            case 4:
                TreatAllAndExit(&queue);
                printf("\n按回车键退出...");
                getchar();
                return 0;

            case 5:
                printf("医生下班了，程序退出。当前还有 %d 名病人未就诊。\n", queue.size);
                DestroyQueue(&queue);
                return 0;

            default:
                printf("无效选项，请重新输入。\n");
        }
    }

    return 0;
}
