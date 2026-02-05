#include "dlist.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
  List list;
  list_init(&list);

  list_insert_back(&list, "alpha");
  assert(list_find(&list, "alpha") != NULL);
  assert(list_delete_value(&list, "alpha") == true);
  assert(list_find(&list, "alpha") == NULL);

  list_free(&list);
  puts("All tests passed.");
  return 0;
}

