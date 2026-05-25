#include <stdio.h>
#define INT_MAX 6666
#define MAX_VERTICES 20


void primMST(int graph[MAX_VERTICES][MAX_VERTICES], int numVertices) {
    int lowcost[MAX_VERTICES];  // 路径长度
    int closest[MAX_VERTICES];
    int min, k;
    // 初始化lowcost、closest数组
    for(int i = 1; i < numVertices; i++) {
        lowcost[i] = graph[0][i];
        closest[i] = 0;  //
    }
    closest[0] = -1;  // 第一个顶点被选中
    for(int i = 1; i < numVertices; i++) {
        min = INT_MAX;
        k = i;
        // 获取lowcost数组中的一个最小权值对应的下标
        for(int j = 0; j < numVertices; j++) {
            if(lowcost[j] < min && closest[j] != -1) {  // 权值最小且顶点未被选中
                min = lowcost[j];
                k = j;
            }
        }
        printf("%d,%d,%d\n", closest[k], k, lowcost[k]);  //
        closest[k] = -1;  // 当前顶点已经被选过
        for(int j = 1; j < numVertices; j++) {
            if(closest[j] != -1 && graph[k][j] < lowcost[j]) {  // 从图中第k个顶点开始，找出最小的路径
                lowcost[j] = graph[k][j];
                closest[j] = k;
            }
        }
    }
}

int main() {
    int numVertices, numEdges;
    int graph[MAX_VERTICES][MAX_VERTICES];

    scanf("%d%d", &numVertices, &numEdges);

    // 初始化邻接矩阵
    for (int i = 0; i < numVertices; i++) {
        for (int j = 0; j < numVertices; j++) {
            graph[i][j] = INT_MAX;
        }
    }

    // 读取边的信息并构建邻接矩阵
    int u, v, weight;
    for (int i = 0; i < numEdges; i++) {
        scanf("%d%d%d", &u, &v, &weight);
        graph[u][v] = weight;  // 编号从n开始就减n
        graph[v][u] = weight;  // 无向图
    }

    primMST(graph, numVertices);

    return 0;
}
