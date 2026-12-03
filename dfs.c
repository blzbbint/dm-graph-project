#include <stdio.h>
#include "graph.h"

/* DFS에서 사용할 스택 */
static int stack[MAXV * MAXV];

/* 깊이 우선 탐색 */
void DM_DFS(int start) {
    int visited[MAXV + 1] = {0};
    int top = -1;
    int first = 1;

    if (n < 1 || n > MAXV || start < 1 || start > n) {
        return;
    }

    printf("깊이 우선 탐색\n");

    /* 시작 정점을 스택에 삽입 */
    stack[++top] = start;

    while (top >= 0) {
        int current = stack[top--];

        /* 이미 방문한 정점이면 건너뜀 */
        if (visited[current]) {
            continue;
        }

        visited[current] = 1;

        /* 방문 순서 출력 */
        if (first) {
            printf("%d", current);
            first = 0;
        } else {
            printf(" - %d", current);
        }

        /* 작은 번호의 정점이 먼저 방문되도록 역순 삽입 */
        for (int next = n; next >= 1; next--) {
            if (GraphMatrix_1[current][next] != 0 &&
                !visited[next]) {
                stack[++top] = next;
            }
        }
    }

    printf("\n");
}
