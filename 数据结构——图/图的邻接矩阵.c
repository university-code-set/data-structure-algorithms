#include <stdio.h>
#define LEN 30


typedef struct {
    int num_edge, num_vertex;  // 边、顶点总数
    char vertex[LEN];  // 存放顶点的数组
    int edges[LEN][LEN]; // 邻接矩阵
}graph;

void init_edges(graph *g) {
    /* 初始化邻接矩阵 */
    for(int i = 0; i < g->num_edge; i++) {
        for(int j = 0; j < g->num_edge; j++) {
            g->edges[i][j] = 0;
        }
    }
}

void create_graph(graph *g) {
    /* 创建图 */
    char v1, v2;
    for(int i = 0; i < g->num_vertex; i++) {
        printf("请输入第%d个顶点：", i + 1);
        scanf(" %c", &g->vertex[i]);
    }
    for (int i = 0; i < g->num_edge; i++) {
        scanf(" %c,%c", &v1, &v2);
        for (int j = 0; j < g->num_vertex; j++) {
            for (int k = 0; k < g->num_vertex; k++) {
                if(v1 == g->vertex[j] && v2 == g->vertex[k]) {
                    g->edges[j][k] = 1;
                    g->edges[k][j] = 1;  // 加上该语句就是无向邻接矩阵
                }
            }
        }
    }
}

void output_graph(graph *g) {
    /* 输出邻接矩阵 */
    for (int i = 0; i < g->num_vertex; i++) {
        for (int j = 0; j < g->num_vertex; j++) {
            printf("%d ", g->edges[i][j]);
        }
        printf("\n");
    }
}

int main() {
    graph g;
    printf("请输入顶点数：");
    scanf("%d", &g.num_vertex);
    printf("请输入边数：");
    scanf("%d", &g.num_edge);
    init_edges(&g);  // 初始化邻接矩阵
    create_graph(&g);  // 创造邻接矩阵
    output_graph(&g);  // 输出邻接矩阵
    return 0;
}
