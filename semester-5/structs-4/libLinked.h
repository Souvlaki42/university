#ifndef LINKED_H
#define LINKED_H

// Δυναμική δυπλά συνδεδεμένη λίστα
typedef struct node {
  int id;
  char *fullname;
  int semester;
  struct node *prev;
  struct node *next;
} Node;

void linked_init(Node **list);
void linked_insert(Node **list, int id, char* fullname, int semester);
void linked_remove(Node **list, int id);
Node* linked_search_id(Node **list, int id);
Node* linked_search_name(Node **list, char *fullname);
void linked_clear(Node **list);
void linked_traverse(Node **list);


#endif