#include <stdio.h>
#include <string.h>
#include "graph.h"

/* 깊이 우선 탐색. 시작점 start. 방문 순서 출력. */
static int visited[MAXV + 1] = {0}; // 방문 표시
static int first;                    // 첫 번째로 출력하는 정점인지

static void DFS_recursive(int current, int n, int visited[]) {
    visited[current] = 1; //방문 표시
    if (first) {
        printf("%d", current);           // 첫 정점: 구분자 없음
        first = 0;
    } else {
        printf(" - %d", current);        // 이후 정점: " - " 다음에 번호 (끝 공백 없음)
    }
    for (int i = 1; i <= n; i++) {
        if (GraphMatrix_1[current][i] == 1 && !visited[i]) {
            DFS_recursive(i, n, visited);
        }
    }
}

void DM_DFS(int start) {
    memset(visited, 0, sizeof(visited));
    first = 1;
    printf("깊이 우선 탐색\n");
    DFS_recursive(start, n, visited);
    printf("\n");
}
