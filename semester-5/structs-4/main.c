#include "libLinked.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  Node *list;
  linked_init(&list);

  linked_insert(&list, 18390206, "Κεφτές Κώστας", 17);
  linked_insert(&list, 21390079, "Κουλάκης Γιάννης", 13);
  linked_insert(&list, 24390025, "Γεωργίου Μαρία", 5);
  linked_insert(&list, 25390102, "Παπαδάκης Νίκος", 3);
  linked_insert(&list, 25390141, "Μόσκου Άννα", 3);

  linked_remove(&list, 18390206);

  Node *by_id = linked_search_id(&list, 24390025);
  if (by_id != NULL) {
    printf("Βρέθηκε! %s\n", by_id->fullname);
  }

  Node *by_name = linked_search_name(&list, "Κουλάκης Γιάννης");
  if (by_name != NULL) {
    printf("Βρέθηκε! %d\n", by_id->id);
  }

  if (by_id != NULL) {
    by_id->semester = 6;
    free(by_id);
  }

  if (by_name != NULL) {
    by_name->id = 20390079;
    free(by_name);
  }

  Node *sem3;
  linked_init(&sem3);

  while (list != NULL) {
    Node *temp = list;
    list = temp->next;

    if (temp->semester == 3) {
      linked_insert(&sem3, temp->id, temp->fullname, temp->semester);
    }
  }

  linked_clear(&list);

  linked_traverse(&sem3);

  linked_clear(&sem3);

  return 0;
}