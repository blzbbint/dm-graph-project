#include <stdio.h>
#include <stdlib.h>
#include <string.h> //for memset
#include "graph.h"

/* 공용 전역 변수 정의 */
int adj[MAXV + 1][MAXV + 1];
int n;

int main(void) {
    FILE *fp;

    if(type == 1) {                 //input1.txt
        fp = fopen("input1.txt", "r");
    }else if(type == 2) {           //input2.txt
        fp = fopen("input2.txt", "r");
    }else {
        printf("UnMatch Type\n");
        return 1;
    }
    if(fp == NULL) {
        printf("Fail to open\n");
        return 1;
    }
    int count = 1;                       // 그래프 numbering
    n = 1;
    while(fscanf(fp, "%d", &n ) == 1) {     //노드 개수 파악
        fgetc(fp);
        memset(arr,0,sizeof(arr));          //배열 초기화
        char line[256];                     //그래프 저장 배열
        if(type == 1) {
            for (int i = 0; i < n; i++) {
                if (fgets(line, sizeof(line), fp) != NULL) { //그래프 저장
                    int num = 0;
                    int locate = 0;
                    int u, v;
                    if (sscanf(line, "%d%n", &u, &num) == 1) {
                        locate += num;
                        while (sscanf(line + locate, "%d%n", &v, &num) == 1) {
                            adj[u][v] = 1;
                            locate += num;  
                        }
                    }
                }
            }
            printf("그래프 [%d]\n",count);
            printf("----------------------------\n");
            DM_DFS(n);
            //DM_BFS(n);
            printf("============================\n");
            count++;
        }
        else if(type == 2) {
            n = 1;
            //미구현
        }
    }
    return 0;
    
    /* input2.txt 읽어 각 그래프마다 DM_SP(1) 호출 */
    /* 담당자가 구현 */
    return 0;
}
