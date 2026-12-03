#include <stdio.h>
#include "graph.h"

/* 배열을 이용한 큐 구조체 */
typedef struct {
    int data[MAXV];
    int front;
    int rear;
} Queue;

/* 큐 초기화 */
static void initQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
}

/* 큐가 비어 있는지 확인 */
static int isEmpty(Queue *q) {
    return q->front == q->rear;
}

/* 큐의 뒤에 정점 삽입 */
static void enqueue(Queue *q, int value) {
    q->data[q->rear] = value;
    q->rear++;
}

/* 큐의 앞에서 정점 꺼내기 */
static int dequeue(Queue *q) {
    int value = q->data[q->front];
    q->front++;
    return value;
}

/* 너비 우선 탐색 */
void DM_BFS(int start) {
    int visited[MAXV + 1] = {0};
    Queue q;

    if (n < 1 || n > MAXV || start < 1 || start > n) {
        return;
    }

    initQueue(&q);

    /* 시작 정점을 큐에 삽입 */
    visited[start] = 1;
    enqueue(&q, start);

    while (!isEmpty(&q)) {
        int current = dequeue(&q);

        /* 첫 정점 앞에는 구분자를 출력하지 않음 */
        if (q.front > 1) {
            printf(" - ");
        }

        printf("%d", current);

        /* 인접 정점을 오름차순으로 탐색 */
        for (int next = 1; next <= n; next++) {
            if (GraphMatrix_1[current][next] != 0 &&
                !visited[next]) {

                visited[next] = 1;
                enqueue(&q, next);
            }
        }
    }

    printf("\n");
}
