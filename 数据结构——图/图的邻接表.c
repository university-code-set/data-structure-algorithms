#include <stdio.h>
#include <stdlib.h>

// 边节点结构
typedef struct EdgeNode {
    int dest;                 // 目标顶点
    struct EdgeNode *next;    // 指向下一条边的指针
} EdgeNode;

// 顶点节点结构
typedef struct VertexNode {
    char data;                // 顶点数据
    EdgeNode *edges;         // 指向第一条边的指针
} VertexNode;

// 图结构
typedef struct Graph {
    int numVertices;         // 顶点数量
    VertexNode *vertices;    // 顶点数组
} Graph;

// 创建顶点节点
VertexNode *createVertexNode(char data) {
    VertexNode *vertex = (VertexNode *)malloc(sizeof(VertexNode));
    vertex->data = data;
    vertex->edges = NULL;
    return vertex;
}

// 创建边节点
EdgeNode *createEdgeNode(int dest) {
    EdgeNode *edge = (EdgeNode *)malloc(sizeof(EdgeNode));
    edge->dest = dest;
    edge->next = NULL;
    return edge;
}

// 添加边
void addEdge(Graph *graph, int src, int dest) {
    // 创建边节点
    EdgeNode *edge = createEdgeNode(dest);

    // 将边节点插入到源顶点的边链表中
    edge->next = graph->vertices[src].edges;
    graph->vertices[src].edges = edge;

    // 由于是无向图，所以需要将边同时添加到目标顶点的边链表中
    edge = createEdgeNode(src);
    edge->next = graph->vertices[dest].edges;
    graph->vertices[dest].edges = edge;
}

// 创建图
Graph *createGraph(int numVertices) {
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    graph->numVertices = numVertices;
    graph->vertices = (VertexNode *)malloc(numVertices * sizeof(VertexNode));
    char data;

    // 初始化顶点数组
    for (int i = 0; i < numVertices; i++) {
        printf("第%d个顶点信息：", i + 1);
        scanf(" %c", &data);
        graph->vertices[i] = *createVertexNode(data);
    }
    return graph;
}

// 打印图的邻接表表示
void printGraph(Graph *graph) {
    for (int i = 0; i < graph->numVertices; i++) {
        printf("顶点 %c:", graph->vertices[i].data);
        EdgeNode *edge = graph->vertices[i].edges;

        while (edge != NULL) {
            printf(" %d", edge->dest);
            edge = edge->next;
        }
        printf("\n");
    }
}

int main() {
    int numVertices, numEdges;
    int a, b;
    scanf("%d", &numVertices);
    scanf("%d", &numEdges);
    Graph *graph = createGraph(numVertices);
    // 添加边
    for (int i = 0; i < numEdges; i++) {
        scanf("%d,%d", &a, &b);
        addEdge(graph, a, b);
    }


    // 打印图的邻接表
    printGraph(graph);

    return 0;
}

