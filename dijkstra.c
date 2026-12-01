#include <stdio.h>
#include "graph.h"

/* Dijkstra. start에서 모든 정점까지 최단 경로 및 길이 출력.
 * - adj[i][j] = 가중치 (0이면 간선 없음), 정점 번호 1..n
 * - 거리가 같으면 먼저 찾은 경로 유지 → 갱신은 < 일 때만
 * - 다음 정점 선택 시 거리가 같으면 번호가 작은 정점 먼저
 * - 배열은 static: 다른 파일의 전역 변수(visited 등)와 이름 충돌 방지 */

static int dist[MAXV + 1];   /* start에서의 최단 거리 */
static int prev[MAXV + 1];   /* 최단 경로에서 직전 정점 (0 = 없음) */
static int done[MAXV + 1];   /* 최단 거리 확정 여부 (집합 S) */

static void print_path(int v) {
    int path[MAXV + 1];
    int len = 0;

    for (int u = v; u != 0; u = prev[u])   /* v → start 방향으로 거슬러 올라감 */
        path[len++] = u;

    printf("정점 [%d]: ", v);
    printf("%d", path[len - 1]);           /* 역순으로 출력: start → v */
    for (int i = len - 2; i >= 0; i--)
        printf(" - %d", path[i]);
    printf(", 길이: %d\n", dist[v]);
}

void DM_SP(int start) {
    /* 1. 초기화 */
    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
        prev[i] = 0;
        done[i] = 0;
    }
    dist[start] = 0;

    /* 2. 정점 n개를 하나씩 확정 */
    for (int k = 1; k <= n; k++) {
        int w = 0;
        for (int i = 1; i <= n; i++)       /* 미확정 정점 중 dist 최소 (동률이면 작은 번호) */
            if (!done[i] && dist[i] < INF && (w == 0 || dist[i] < dist[w]))
                w = i;
        if (w == 0) break;                 /* 남은 정점은 도달 불가 */
        done[w] = 1;

        /* 3. w를 거쳐 가는 경로가 더 짧으면 갱신 (< 만 사용) */
        for (int v = 1; v <= n; v++) {
            if (!done[v] && GraphMatrix_2[w][v] != 0 && dist[w] + GraphMatrix_2[w][v] < dist[v]) {
                dist[v] = dist[w] + GraphMatrix_2[w][v];
                prev[v] = w;
            }
        }
    }

    /* 4. 출력: 시작점, 그다음 정점 번호 순서대로 */
    printf("시작점: %d\n", start);
    for (int v = 1; v <= n; v++) {
        if (v == start) continue;
        if (dist[v] == INF)
            printf("정점 [%d]: 도달 불가\n", v);
        else
            print_path(v);
    }
}
