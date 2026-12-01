#include <stdio.h>
#include "graph.h"

/* 큐를 이용해 시작점에서 가까운 정점부터 방문한다. */
void DM_BFS(int start) {
    int visited[MAXV + 1] = {0};
    int queue[MAXV];
    int front = 0;
    int rear = 0;

    if (n < 1 || n > MAXV || start < 1 || start > n) {
        return;
    }

    /* 큐에 넣을 때 방문 표시를 해서 중복으로 들어가지 않게 한다. */
    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int current = queue[front++];

        /* 첫 정점 앞에는 구분자를 출력하지 않는다. */
        if (front > 1) {
            printf(" - ");
        }
        printf("%d", current);

        /* 인접 행렬에서 작은 번호의 정점부터 확인한다. */
        for (int next = 1; next <= n; next++) {
            if (GraphMatrix_1[current][next] != 0 && !visited[next]) {
                visited[next] = 1;
                queue[rear++] = next;
            }
        }
    }

    printf("\n");
}