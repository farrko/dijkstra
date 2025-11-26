#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include "graphs/graphs.h"
#include "linkedlist/linkedlist.h"
#include "linkedlist/nodes.h"
#include "priority_queue/priority_queue.h"

struct graph_t {
  llist_t *nodes;
};

struct gnode_t {
  void *data;
  void (*destructor)(void *);
  llist_t *connections;
};

struct connections_t {
  gnode_t *dst;
  double weight;
};

struct dijkstra_directions_t {
  gnode_t *from;
  gnode_t *to;
  double cost;
};

gnode_t *gnode_init(void *data, void (*destructor)(void *)) {
  gnode_t *gnode = malloc(sizeof(gnode_t));
  if (gnode == NULL) {
    printf("Erro na alocação de memória.\n");
    exit(1);
  }

  gnode->data = data;
  gnode->destructor = destructor;
  gnode->connections = llist_init();

  return gnode;
}

void *gnode_get_data(gnode_t *gnode) {
  return gnode->data;
}

llist_t *gnode_get_connections(gnode_t *gnode) {
  return gnode->connections;
}

void gnode_destroy(void *gnode) {
  gnode_t *gn = (gnode_t *) gnode;

  if (gn->data != NULL) gn->destructor(gn->data);

  llist_destroy(gn->connections);
  free(gn);
}

graph_t *graph_init() {
  graph_t *graph = malloc(sizeof(graph_t));
  if (graph == NULL) {
    printf("Erro na alocação de memória.\n");
    exit(1);
  }

  graph->nodes = llist_init();
  return graph;
}

llist_t *graph_get_nodes(graph_t *graph) {
  return graph->nodes;
}

void graph_add_node(graph_t *graph, gnode_t *node) {
  llist_insertat_end(graph->nodes, node_init(node, gnode_destroy));
}

void graph_add_edge(graph_t *graph, gnode_t *src, gnode_t *dst, double weight) {
  llist_t *nodes = graph->nodes;
  node_t *current = llist_get_head(nodes);

  bool src_exists_in_graph = false;
  bool dst_exists_in_graph = false;

  for (size_t i = 0; i < llist_get_length(nodes); i++) {
    void *nval = node_get_value(current);
    if (nval == src) src_exists_in_graph = true;
    if (nval == dst) dst_exists_in_graph = true;

    if (src_exists_in_graph && dst_exists_in_graph) break;

    current = node_get_rpt(current);
  }

  if (!src_exists_in_graph || !dst_exists_in_graph) {
    printf("O gnode de source ou destination não está presente no grafo.\n");
    return;
  }

  connections_t *conn = malloc(sizeof(connections_t));
  if (conn == NULL) {
    printf("Erro na alocação de memória.\n");
    exit(1);
  }

  conn->dst = dst;
  conn->weight = weight;

  llist_insertat_end(src->connections, node_init(conn, free));
}

void graph_destroy(graph_t *graph) {
  llist_destroy(graph->nodes);
  free(graph);
}

gnode_t *conn_get_dst(connections_t *conn) {
  return conn->dst;
}

int conn_get_weight(connections_t *conn) {
  return conn->weight;
}

static dijkstra_directions_t *find_direction_in_ll(llist_t *paths, gnode_t *to) {
  node_t *current = llist_get_head(paths);
  size_t length = llist_get_length(paths);

  for (size_t i = 0; i < length; i++) {
    dijkstra_directions_t *di = (dijkstra_directions_t *) node_get_value(current);
    if (di->to == to) return di;

    current = node_get_rpt(current);
  }

  return NULL;
}

llist_t *graph_dijkstra(graph_t *graph, gnode_t *start, gnode_t *end) {
  priqueue_t *pq = pq_init();
  llist_t *shortest_paths = llist_init();
  llist_t *final_shortest_distance = llist_init();

  node_t *graph_current = llist_get_head(graph->nodes);
  size_t graph_nodes_count = llist_get_length(graph->nodes);

  for (size_t i = 0; i < graph_nodes_count; i++) {
    dijkstra_directions_t *di = malloc(sizeof(dijkstra_directions_t));
    if (di == NULL) {
      printf("Erro na alocação de memória.\n");
      exit(1);
    }

    gnode_t *to = (gnode_t *) node_get_value(graph_current);

    di->from = start;
    di->to = to;
    di->cost = (start == to) ? 0 : INFINITY;

    llist_insertat_end(shortest_paths, node_init(di, free));

    graph_current = node_get_rpt(graph_current);
  }
  
  size_t start_conn_length = llist_get_length(start->connections);
  node_t *start_conn_current = llist_get_head(start->connections);

  for (size_t i = 0; i < start_conn_length; i++) {
    connections_t *conn = node_get_value(start_conn_current);

    dijkstra_directions_t *di = malloc(sizeof(dijkstra_directions_t));
    if (di == NULL) {
      printf("Erro na alocação de memória.\n");
      exit(1);
    }

    di->from = start;
    di->to = conn->dst;
    di->cost = conn->weight;

    pq_enqueue(pq, node_init(di, free), conn->weight);
    start_conn_current = node_get_rpt(start_conn_current);
  }

  while(true) {
    node_t *current = pq_dequeue(pq);
    if (current == NULL) break;

    dijkstra_directions_t *current_data = node_get_value(current);
    free(current);

    printf("FROM PRIORITY QUEUE:\n");
    printf("- From: %d\n", *((int *) current_data->from->data));
    printf("- To: %d\n", *((int *) current_data->to->data));
    printf("- Cost: %f\n", current_data->cost);

    dijkstra_directions_t *in_shortest_ll = find_direction_in_ll(shortest_paths, current_data->to);

    if (current_data->cost < in_shortest_ll->cost) {
      in_shortest_ll->from = current_data->from;
      in_shortest_ll->cost = current_data->cost;
    } else continue;

    if (current_data->to == end) {
      free(current_data);
      break;
    }

    gnode_t *gnode = current_data->to;
    node_t *conn_node = llist_get_head(gnode->connections);
    for (size_t i = 0; i < llist_get_length(gnode->connections); i++) {
      connections_t *conn = node_get_value(conn_node);

      dijkstra_directions_t *di = malloc(sizeof(dijkstra_directions_t));
      if (di == NULL) {
        printf("Erro na alocação de memória.\n");
        exit(1);
      }

      di->from = current_data->to;
      di->to = conn->dst;
      di->cost = current_data->cost + conn->weight;

      printf("INTO PRIORITY QUEUE:\n");
      printf("- From: %d\n", *((int *) di->from->data));
      printf("- To: %d\n", *((int *) di->to->data));
      printf("- Cost: %f\n", di->cost);

      pq_enqueue(pq, node_init(di, free), di->cost);
      conn_node = node_get_rpt(conn_node);
    }

    free(current_data);
  }

  dijkstra_directions_t *final_connection = find_direction_in_ll(shortest_paths, end);
  while(true) {
    dijkstra_directions_t *di = malloc(sizeof(dijkstra_directions_t));
    if (di == NULL) {
      printf("Erro na alocação de memória.\n");
      exit(1);
    }

    di->from = final_connection->from;
    di->to = final_connection->to;
    di->cost = final_connection->cost;

    llist_insertat_start(final_shortest_distance, node_init(di, free));

    if (final_connection->from == start) break;

    final_connection = find_direction_in_ll(shortest_paths, final_connection->from);
  }

  llist_destroy(shortest_paths);
  pq_destroy(pq);

  return final_shortest_distance;
}

gnode_t *dijd_get_from(dijkstra_directions_t *dijd) {
  return dijd->from;
}
gnode_t *dijd_get_to(dijkstra_directions_t *dijd) {
  return dijd->to;
}
double dijd_get_cost(dijkstra_directions_t *dijd) {
  return dijd->cost;
}
