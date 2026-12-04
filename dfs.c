#include <stdio.h>
#include <string.h>
#include "graph.h"

/* DFS에서 사용할 스택 */
static int stack[MAXV * MAXV];
static int visited[MAXV + 1];
static int top = -1;
static int first;

/* 스택에 정점 삽입 */
static void push(int value) {
    if (top >= MAXV * MAXV - 1) {
        printf("Stack Full\n");
    } else {
        stack[++top] = value;
    }
}

/* 스택에서 정점 꺼내기 */
static int pop(void) {
    if (top < 0) {
        printf("Stack Empty\n");
        return -1;
    }

    return stack[top--];
}

/* 깊이 우선 탐색 */
void DM_DFS(int start) {
    if (n < 1 || n > MAXV || start < 1 || start > n) {
        return;
    }

    memset(visited, 0, sizeof(visited));
    top = -1;
    first = 1;

    printf("깊이 우선 탐색\n");
    push(start);

    while (top >= 0) {
        int current = pop();

        if (visited[current]) {
            continue;
        }

        visited[current] = 1;

        if (first) {
            printf("%d", current);
            first = 0;
        } else {
            printf(" - %d", current);
        }

        for (int next = n; next >= 1; next--) {
            if (GraphMatrix_1[current][next] != 0 &&
                !visited[next]) {
                push(next);
            }
        }
    }

    printf("\n");
}
