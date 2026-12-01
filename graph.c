
#include "DS.h"

/*
  Графыг эхлүүлэх функц.
*/
void gr_init_graph(Graph *g, int n)
{
    int i;
    g->adj = (List *) malloc(sizeof(List) * (n + 1));
    g->n = n;
    g->m = 0;

    for (i = 0; i <= n; i++) {
        g->adj[i].head = g->adj[i].tail = NULL;
        g->adj[i].len = 0;
    }
}

/*
  Гүний хайлтаар холбоост бүрдлүүдийг олох функц.
*/
void gr_connected_components(Graph *g, int *cc)
{
 int *visited = (int *)calloc(g->n + 1, sizeof(int));
    int *stack = (int *)malloc(sizeof(int) * (g->n + 1));

    cc[0] = 0;

    for (int i = 1; i <= g->n; i++) {
        if (visited[i])
            continue;

        cc[0]++;
        int count = 0;
        int top = 0;

        stack[top++] = i;
        visited[i] = 1;

        while (top > 0) {
            int u = stack[--top];
            count++;

            Elm *p;
            for (p = g->adj[u].head; p != NULL; p = p->next) {
                int v = p->x;

                if (!visited[v]) {
                    visited[v] = 1;
                    stack[top++] = v;
                }
            }
        }

        cc[cc[0]] = count;
    }

    free(visited);
    free(stack);
}
    /* Энд функцийг хэрэгжүүл */
}

/*
  Чиглэлгүй графт ирмэг нэмэх функц.
*/
void gr_add_edge(Graph *g, int x, int y)
{
l_push_back(&g->adj[x], y);
    l_push_back(&g->adj[y], x);

    g->m++;    /* Энд функцийг хэрэгжүүл */
}
