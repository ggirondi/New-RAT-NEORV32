#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NUM_NODES 7
#define NONE 9999

struct _NODE { int iDist; int iPrev; };
typedef struct _NODE NODE;
struct _QITEM { int iNode; int iDist; int iPrev; struct _QITEM *qNext; };
typedef struct _QITEM QITEM;

QITEM *qHead = NULL;
int num_nodes;
int** AdjMatrix;
int g_qCount = 0;
NODE* rgnNodes;
int ch, iPrev, iNode, i, iCost, iDist;

/* Result buffer: all paths collected here, printed once at the end */
static char result_buf[512];

static void buf_append(const char *s) {
    strncat(result_buf, s, sizeof(result_buf) - strlen(result_buf) - 1);
}

static void buf_path(NODE *rgnNodes, int chNode) {
    char tmp[16];
    if (rgnNodes[chNode].iPrev != NONE)
        buf_path(rgnNodes, rgnNodes[chNode].iPrev);
    snprintf(tmp, sizeof(tmp), " %d", chNode);
    buf_append(tmp);
}

void enqueue(int iNode, int iDist, int iPrev) {
    QITEM *qNew = (QITEM *) malloc(sizeof(QITEM));
    QITEM *qLast = qHead;
    if (!qNew) return;
    qNew->iNode = iNode; qNew->iDist = iDist;
    qNew->iPrev = iPrev; qNew->qNext = NULL;
    if (!qLast) qHead = qNew;
    else { while (qLast->qNext) qLast = qLast->qNext; qLast->qNext = qNew; }
    g_qCount++;
}

void dequeue(int *piNode, int *piDist, int *piPrev) {
    QITEM *qKill = qHead;
    if (qHead) {
        *piNode = qHead->iNode; *piDist = qHead->iDist; *piPrev = qHead->iPrev;
        qHead = qHead->qNext; free(qKill); g_qCount--;
    }
}

int qcount(void) { return g_qCount; }

void dijkstra(int chStart, int chEnd) {
    char tmp[32];
    for (ch = 0; ch < num_nodes; ch++) {
        rgnNodes[ch].iDist = NONE; rgnNodes[ch].iPrev = NONE;
    }
    if (chStart == chEnd) {
        buf_append("0:");
        snprintf(tmp, sizeof(tmp), "%d", chStart);
        buf_append(tmp);
        return;
    }
    rgnNodes[chStart].iDist = 0; rgnNodes[chStart].iPrev = NONE;
    enqueue(chStart, 0, NONE);
    while (qcount() > 0) {
        dequeue(&iNode, &iDist, &iPrev);
        for (i = 0; i < num_nodes; i++) {
            if ((iCost = AdjMatrix[iNode][i]) != NONE) {
                if ((NONE == rgnNodes[i].iDist) ||
                    (rgnNodes[i].iDist > (iCost + iDist))) {
                    rgnNodes[i].iDist = iDist + iCost;
                    rgnNodes[i].iPrev = iNode;
                    enqueue(i, iDist + iCost, iNode);
                }
            }
        }
    }
    /* append "cost:path" to result buffer */
    snprintf(tmp, sizeof(tmp), "%d:", rgnNodes[chEnd].iDist);
    buf_append(tmp);
    buf_path(rgnNodes, chEnd);
}

int main(void) {
    int i, j;
    static int adj[7][7] = {
        {32,32,54,12,52,56,8}, {76,54,65,14,89,69,4},
        {38,31,75,40,61,21,84},{80,16,53,14,94,29,77},
        {59,7,14,78,79,45,54}, {94,41,3,61,27,19,33},
        {3,55,41,76,49,68,83},
    };
    num_nodes = 7;
    rgnNodes = (NODE*) malloc(num_nodes * sizeof(NODE));
    AdjMatrix = (int**) malloc(num_nodes * sizeof(int*));
    for (i = 0; i < num_nodes; i++) {
        AdjMatrix[i] = (int*) malloc(num_nodes * sizeof(int));
        for (j = 0; j < num_nodes; j++) AdjMatrix[i][j] = adj[i][j];
    }
    result_buf[0] = '\0';
    for (i = 0; i < num_nodes; i++) {
        if (i > 0) buf_append("|");
        dijkstra(i, (i + num_nodes/2) % num_nodes);
    }
    printf("%s Done_Done\n", result_buf);
    for (i = 0; i < num_nodes; i++) free(AdjMatrix[i]);
    free(AdjMatrix); free(rgnNodes);
    return 0;
}
