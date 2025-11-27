#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "graphs/graphs.h"
#include "linkedlist/linkedlist.h"
#include "linkedlist/nodes.h"
#include "hashmap/hashmap.h"
#include <inttypes.h>

int main() {
  srand(time(NULL));

  const int N = 16384 * 4;

  graph_t *graph = graph_init();
  llist_t *nodes_list = graph_get_nodes(graph);
  hashmap_t *nodes_hm = hm_init(N);

  clock_t insertion_clock;
  insertion_clock = clock();

  for (int i = 1; i <= N; i++) {
    int *data = malloc(sizeof(int));
    *data = i;

    gnode_t *n = gnode_init(data, free);
    graph_add_node(graph, n);
    hm_set(nodes_hm, i, n, NULL);
  }

  printf("post node creation\n");

  for (size_t i = 1; i <= N; i++) {
    printf("circular connection - node %zu\n", i);
    gnode_t *src = hm_get(nodes_hm, i);
    gnode_t *dst = hm_get(nodes_hm, (i % N) + 1);

    double cost = (rand() % 256) + 1;

    graph_add_edge(graph, src, dst, cost);
  }

  printf("post ring connection creation\n");

  for (size_t i = 1; i <= N; i++) {
    printf("random connection - node %zu\n", i);
    gnode_t *src = hm_get(nodes_hm, i);

    for (size_t j = 0; j < 1; j++) {
      uint64_t target;
      do {
        target = rand() % N + 1;
      } while (target == i);

      gnode_t *dst = hm_get(nodes_hm, target);

      double cost = (rand() % 256) + 1;
      graph_add_edge(graph, src, dst, cost);
    }
  }

  printf("post random connection creation.\n");
  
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
    int graph_id = *((int *) gnode_get_data(dijd_get_node(conn)));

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
  hm_destroy(nodes_hm);
}
