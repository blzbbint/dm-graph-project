#include <stdio.h>
#include "graph.h"

/* 배열을 이용한 큐 구조체 */
typedef struct {
    int data[MAXV];
    int front;
    int rear;
} Queue;

/* 큐 초기화(initialize) */
static void initQueue(Queue *q) {
    q->front = 0;   // 포인터가 가리키는 구조체의 front 멤버, (*q).front라 작성해도됨
    q->rear = 0;
}

/* 큐가 비어 있는지 확인 */
static int isEmpty(Queue *q) {
    return q->front == q->rear;
} 
// static 사용하여 다른 소스 파일에서도 동일 함수명의 함수 썼을 때 충돌 발생 방지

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

/* 큐를 이용해 시작점에서 가까운 정점부터 방문 */
void DM_BFS(int start) {
    int visited[MAXV + 1] = {0};
    Queue q;

    if (n < 1 || n > MAXV || start < 1 || start > n) {
        return;
    }   // 잘못된 그래프 정보나 시작 정점이 들어왔을때 오류 생기는거 방지

    initQueue(&q);  // 큐 초기화

    printf("너비 우선 탐색\n");

    /* 큐에 넣을 때 방문 표시를 해서 중복으로 들어가지 않게함 */
    visited[start] = 1;
    enqueue(&q, start);

    while (!isEmpty(&q)) {
        int current = dequeue(&q);

        /* 첫 정점 앞에는 구분자(-)를 출력하지 않음 */
        if (q.front > 1) {
            printf(" - ");
        }
        printf("%d", current);

        /* 인접 행렬에서 작은 번호의 정점부터 확인 */
        for (int next = 1; next <= n; next++) {
            if (adj[current][next] != 0 && !visited[next]) {
                visited[next] = 1;
                enqueue(&q, next);
            }
        }
    }

    printf("\n");
}