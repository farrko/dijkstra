#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "graphs/graphs.h"
#include "linkedlist/linkedlist.h"

int main() {
  srand(time(NULL));

  graph_t *graph = graph_init();
  llist_t *nodes_list = graph_get_nodes(graph);

  const int N = 2048;

  clock_t insertion_clock;
  insertion_clock = clock();

  for (int i = 1; i <= N; i++) {
    int *data = malloc(sizeof(int));
    *data = i;

    gnode_t *n = gnode_init(data, free);
    graph_add_node(graph, n);
  }

  for (int i = 0; i < N; i++) {
    gnode_t *src = node_get_value(llist_getat_index(nodes_list, i));
    gnode_t *dst = node_get_value(llist_getat_index(nodes_list, (i + 1) % N));

    double cost = (rand() % 256) + 1;
    graph_add_edge(graph, src, dst, cost);
  }

  for (int i = 0; i < N; i++) {
    gnode_t *src = node_get_value(llist_getat_index(nodes_list, i));

    for (int c = 0; c < 8; c++) {
      int target;
      do {
        target = rand() % N;
      } while (target == i);

      gnode_t *dst = node_get_value(llist_getat_index(nodes_list, target));

      double cost = (rand() % 256) + 1;
      graph_add_edge(graph, src, dst, cost);
    }
  }
  
  insertion_clock = clock() - insertion_clock;

  gnode_t *start = node_get_value(llist_getat_index(nodes_list, 0));
  gnode_t *end = node_get_value(llist_getat_index(nodes_list, N - 1));

  clock_t dijkstra_clock = clock();
  llist_t *shortest_path = graph_dijkstra(graph, start, end);
  dijkstra_clock = clock() - dijkstra_clock;

  size_t sp_length = llist_get_length(shortest_path);
  printf("\nCAMINHO MAIS RÁPIDO DE %d - %d\n", *((int *) gnode_get_data(start)), *((int *) gnode_get_data(end)));
  printf("- Nodes atravessados: %zu\n", sp_length);

  node_t *current = llist_get_head(shortest_path);
  printf("- %d -> ", *((int *) gnode_get_data(dijd_get_from((dijkstra_directions_t *) node_get_value(current)))));
  for (size_t i = 0; i < sp_length; i++) {
    dijkstra_directions_t *conn = node_get_value(current);
    int graph_id = *((int *) gnode_get_data(dijd_get_to(conn)));

    if (i != sp_length - 1) {
      printf("%d -> ", graph_id);
    } else printf("%d\n", graph_id);

    current = node_get_rpt(current);
  }

  printf("- Custo total de movimento: %f\n", dijd_get_cost((dijkstra_directions_t *) node_get_value(llist_get_tail(shortest_path))));

  printf("\n- Tempo para a inserção de nodes e edges: %.5f segundos.\n", ((double) insertion_clock) / CLOCKS_PER_SEC);
  printf("- Tempo para o cálculo de Dijkstra: %.5f segundos.\n", ((double) dijkstra_clock) / CLOCKS_PER_SEC);

  llist_destroy(shortest_path);
  graph_destroy(graph);
}
