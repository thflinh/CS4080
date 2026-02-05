#include "dlist.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void oom(void) {
  fputs("Out of memory\n", stderr);
  exit(1);
}

static char *str_dup(const char *s) {
  size_t n = strlen(s) + 1;
  char *copy = (char *)malloc(n);
  if (!copy) oom();
  memcpy(copy, s, n);
  return copy;
}

void list_init(List *list) {
  list->head = NULL;
  list->tail = NULL;
  list->size = 0;
}

void list_free(List *list) {
  Node *cur = list->head;
  while (cur) {
    Node *next = cur->next;
    free(cur->value);
    free(cur);
    cur = next;
  }
  list_init(list);
}

Node *list_insert_back(List *list, const char *value) {
  Node *node = (Node *)malloc(sizeof(Node));
  if (!node) oom();

  node->value = str_dup(value);
  node->prev = list->tail;
  node->next = NULL;

  if (list->tail) {
    list->tail->next = node;
  } else {
    list->head = node; // was empty
  }

  list->tail = node;
  list->size++;
  return node;
}

Node *list_find(const List *list, const char *value) {
  for (Node *cur = list->head; cur; cur = cur->next) {
    if (strcmp(cur->value, value) == 0) return cur;
  }
  return NULL;
}

void list_remove_node(List *list, Node *node) {
  if (!node) return;

  if (node->prev) node->prev->next = node->next;
  else            list->head = node->next; // removing head

  if (node->next) node->next->prev = node->prev;
  else            list->tail = node->prev; // removing tail

  free(node->value);
  free(node);

  if (list->size > 0) list->size--;
}

bool list_delete_value(List *list, const char *value) {
  Node *node = list_find(list, value);
  if (!node) return false;
  list_remove_node(list, node);
  return true;
}

