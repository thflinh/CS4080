#ifndef DLIST_H
#define DLIST_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Node {
	char *value;
	struct Node *prev;
	struct Node *next;
} Node;

typedef struct List {
	Node *head;
	Node *tail;
	size_t size;
} List;

void list_init(List *list);
void list_free(List *list);

Node *list_insert_back(List *list, const char *value); //insert at tail
Node *list_find(const List *list, const char *value); //find first match 
bool  list_delete_value(List *list, const char *value);// delete first match
void  list_remove_node(List *list, Node *node);         // delete by pointer

#endif
