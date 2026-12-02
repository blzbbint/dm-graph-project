#include <stdio.h>
#include "graph.h"

/* Dijkstra — 최소 힙(우선순위 큐) + 인접 리스트 버전
 * - GraphMatrix_2[i][j] = 가중치 (0이면 간선 없음), 정점 번호 1..n
 * - 힙은 (거리, 정점번호) 순으로 비교 → 거리가 같으면 작은 번호 먼저 꺼냄
 * - 갱신은 < 일 때만 → 거리가 같으면 먼저 찾은 경로 유지
 * - 도달 여부는 reach[]로 따로 관리 → 거리가 INF와 같아도 정상 처리
 * - 시간복잡도: O((V + E) log E) */

/* ---------- 인접 리스트 ---------- */
static int adjTo[MAXV + 1][MAXV];     /* adjTo[u][k]  = u의 k번째 이웃 */
static int adjW[MAXV + 1][MAXV];      /* adjW[u][k]   = 그 간선의 가중치 */
static int deg[MAXV + 1];             /* u의 이웃 수 */

/* ---------- 최단 경로 정보 ---------- */
static long long dist[MAXV + 1];      /* 시작점에서의 최단 거리 */
static int prev[MAXV + 1];            /* 경로상 직전 정점 (0 = 없음) */
static int reach[MAXV + 1];           /* 1 = 도달 가능 */
static int done[MAXV + 1];            /* 1 = 최단 거리 확정 */

/* ---------- 최소 힙 ---------- */
typedef struct { long long d; int v; } Node;
static Node heap[MAXV * MAXV + 2];
static int hsize;

static int less(Node a, Node b) {                 /* a가 b보다 먼저 나와야 하면 1 */
    return a.d < b.d || (a.d == b.d && a.v < b.v);
}

static void swap(int i, int j) {
    Node t = heap[i]; heap[i] = heap[j]; heap[j] = t;
}

static void push(long long d, int v) {            /* 맨 끝에 넣고 위로 올림 */
    int i = ++hsize;
    heap[i].d = d; heap[i].v = v;
    while (i > 1 && less(heap[i], heap[i / 2])) {
        swap(i, i / 2);
        i /= 2;
    }
}

static Node pop(void) {                           /* 루트를 꺼내고 끝 원소를 아래로 내림 */
    Node top = heap[1];
    heap[1] = heap[hsize--];
    int i = 1;
    while (1) {
        int l = 2 * i, r = 2 * i + 1, m = i;
        if (l <= hsize && less(heap[l], heap[m])) m = l;
        if (r <= hsize && less(heap[r], heap[m])) m = r;
        if (m == i) break;
        swap(i, m);
        i = m;
    }
    return top;
}

/* ---------- 경로 출력 (재귀) ---------- */
static void print_path(int v) {                   /* start → ... → v 순서로 출력 */
    if (prev[v] == 0) {                           /* 시작점 */
        printf("%d", v);
        return;
    }
    print_path(prev[v]);
    printf(" - %d", v);
}

void DM_SP(int start) {
    /* 1. 행렬 → 인접 리스트 */
    for (int u = 1; u <= n; u++) {
        deg[u] = 0;
        for (int v = 1; v <= n; v++) {
            if (GraphMatrix_2[u][v] != 0) {
                adjTo[u][deg[u]] = v;
                adjW[u][deg[u]] = GraphMatrix_2[u][v];
                deg[u]++;
            }
        }
        dist[u] = 0; prev[u] = 0; reach[u] = 0; done[u] = 0;
    }

    /* 2. 시작점을 힙에 넣고 시작 */
    hsize = 0;
    reach[start] = 1;
    push(0, start);

    while (hsize > 0) {
        Node cur = pop();
        int w = cur.v;
        if (done[w]) continue;                    /* 이미 확정된 정점의 옛날 항목은 무시 */
        done[w] = 1;

        /* 3. w의 이웃 v에 대해 더 짧은 경로가 있으면 갱신 (< 만 사용) */
        for (int k = 0; k < deg[w]; k++) {
            int v = adjTo[w][k];
            long long nd = dist[w] + adjW[w][k];
            if (!done[v] && (!reach[v] || nd < dist[v])) {
                reach[v] = 1;
                dist[v] = nd;
                prev[v] = w;
                push(nd, v);
            }
        }
    }

    /* 4. 출력 */
    printf("시작점: %d\n", start);
    for (int v = 1; v <= n; v++) {
        if (v == start) continue;
        if (!reach[v]) {
            printf("정점 [%d]: 도달 불가\n", v);
        } else {
            printf("정점 [%d]: ", v);
            print_path(v);
            printf(", 길이: %lld\n", dist[v]);
        }
    }
}
