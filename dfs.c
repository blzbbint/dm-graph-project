#include <stdio.h>
#include <string.h>
#include "graph.h"

/* 깊이 우선 탐색. 시작점 start. 방문 순서 출력. */
int visited[MAXV + 1] = {0}; // 방문 함수

void DFS_recursive(int current, int n, int visited[]) {
    visited[current] = 1; //방문 표시
    if(current == 1) {
        printf("%d ", current);
    }else {
        printf("- %d ", current);
    }
    for (int i = 1; i <= n; i++) {
        if (GraphMatrix_1[current][i] == 1 && !visited[i]) {
            DFS_recursive(i, n, visited);
        }
    }
}

void DM_DFS(int start) {
    memset(visited, 0, sizeof(visited));
    printf("깊이 우선 탐색\n");
    DFS_recursive(start, n, visited);
    printf("\n");
}
