#include <stdio.h>
#include <stdlib.h>
#include <string.h> // for memset
#include "graph.h"

/* 공용 전역 변수 정의 */
int GraphMatrix_1[MAXV + 1][MAXV + 1];
int GraphMatrix_2[MAXV + 1][MAXV + 1];
int n;

int main(void) {
    FILE *fp;

    /* input1.txt와 input2.txt를 순서대로 처리 */
    for (int type = 1; type <= 2; type++) {

        if (type == 1) {                 // input1.txt
            fp = fopen("input1.txt", "r");
        } else if (type == 2) {          // input2.txt
            fp = fopen("input2.txt", "r");
        } else {
            printf("UnMatch Type\n");
            return 1;
        }

        if (fp == NULL) {
            printf("Fail to open\n");
            return 1;
        }

        int count = 1;                   // 그래프 numbering
        char line[2048];

        while (fscanf(fp, "%d", &n) == 1) {  // 노드 개수 파악

            if (n < 1 || n > MAXV) {
                printf("Invalid vertex count\n");
                fclose(fp);
                return 1;
            }

            fgets(line, sizeof(line), fp);  // 정점 개수 뒤 줄바꿈 처리

            /* 배열 초기화 */
            if (type == 1) {
                memset(GraphMatrix_1, 0, sizeof(GraphMatrix_1));
            } else {
                memset(GraphMatrix_2, 0, sizeof(GraphMatrix_2));
            }

            /* 각 정점의 인접 정보 읽기 */
            for (int i = 0; i < n; i++) {

                if (fgets(line, sizeof(line), fp) != NULL) {
                    int num = 0;
                    int locate = 0;
                    int u, v, weight;

                    if (sscanf(line, "%d%n", &u, &num) == 1) {
                        locate += num;

                        if (u < 1 || u > n) {
                            printf("Invalid vertex number\n");
                            fclose(fp);
                            return 1;
                        }

                        if (type == 1) {

                            /* input1.txt: 인접 정점 정보 */
                            while (sscanf(line + locate, "%d%n", &v, &num) == 1) {

                                if (v < 1 || v > n) {
                                    printf("Invalid adjacent vertex\n");
                                    fclose(fp);
                                    return 1;
                                }

                                GraphMatrix_1[u][v] = 1;
                                locate += num;
                            }

                        } else if (type == 2) {

                            /* input2.txt: 인접 정점과 가중치 정보 */
                            while (sscanf(line + locate, "%d%n", &v, &num) == 1) {
                                locate += num;

                                if (v < 1 || v > n) {
                                    printf("Invalid adjacent vertex\n");
                                    fclose(fp);
                                    return 1;
                                }

                                if (sscanf(line + locate, "%d%n", &weight, &num) != 1) {
                                    printf("Input format error\n");
                                    fclose(fp);
                                    return 1;
                                }

                                GraphMatrix_2[u][v] = weight;

                                if (weight <= 0) {
                                    printf("Invalid edge weight\n");
                                    fclose(fp);
                                    return 1;
                                }

                                locate += num;
                            }
                        }
                    }
                } else {
                    printf("Input format error\n");
                    fclose(fp);
                    return 1;
                }
            }

            /* 그래프 탐방 수행 */
            if (type == 1) {

                if (count == 1) {
                    printf("1. 그래프 탐방 수행 결과\n\n");
                }

                printf("그래프 [%d]\n", count);
                printf("------------------------------\n");

                DM_DFS(1);

                printf("너비 우선 탐색\n");
                DM_BFS(1);

                printf("==============================\n\n");

            }

            /* 최단 경로 수행 */
            else if (type == 2) {

                if (count == 1) {
                    printf("2. 최단 경로 구하기 수행 결과\n\n");
                }

                printf("그래프 [%d]\n", count);
                printf("------------------------------\n");

                DM_SP(1);

                printf("==============================\n\n");
            }

            count++;
        }

        fclose(fp);
    }

    return 0;
}
