#include "libLinked.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void linked_init(Node **list) {
  if (list != NULL) *list = NULL;
}

void linked_insert(Node **list, int id, char *fullname, int semester) {
  if (list == NULL || fullname == NULL) {
    return;
  }

  Node *temp = *list;
  while (temp != NULL) {
    if (temp->id == id) {
      fprintf(stderr, "The list already has that student.\n");
      return;
    }
    temp = temp->next;
  }

  Node *new_node = malloc(sizeof *new_node);
  if (new_node == NULL) {
    perror("malloc");
    return;
  }

  new_node->id = id;
  new_node->fullname = fullname;
  new_node->semester = semester;
  new_node->prev = NULL;
  new_node->next = NULL;

  if (*list == NULL) {
    *list = new_node;
    return;
  }

  Node *tail = *list;
  while (tail->next != NULL) {
    tail = tail->next;
  }

  tail->next = new_node;
  new_node->prev = tail;
}

void linked_remove(Node **list, int id) {
  if (list == NULL) {
    return;
  }

  Node *temp = *list;
  while (temp != NULL) {
    if (temp->id == id) {
      if (temp->prev != NULL) {
        temp->prev->next = temp->next;
      } else {
        *list = temp->next;
      }

      if (temp->next != NULL) {
        temp->next->prev = temp->prev;
      }

      free(temp);
      return;
    }
    temp = temp->next;
  }

  fprintf(stderr, "Student with id %d doesn't exist on the list\n", id);
}

Node *linked_search_id(Node **list, int id) {
  if (list == NULL) {
    return NULL;
  }

  Node * temp = *list;
  while (temp != NULL) {
    if (temp->id == id) {
      return temp;
    }
    temp = temp->next;
  }

  return NULL;
}

Node *linked_search_name(Node **list, char *fullname) {
  if (list == NULL || fullname == NULL) {
    return NULL;
  }

  Node * temp = *list;
  while (temp != NULL) {
    if (temp->fullname != NULL &&
        strcmp(temp->fullname, fullname) == 0) {
      return temp;
    }
    temp = temp->next;
  }

  return NULL;
}

void linked_traverse(Node **list) {
  if (list == NULL) {
    return;
  }

  Node * temp = *list;
  while (temp != NULL) {
    printf("Φοιτητής %d με όνομα %s στο εξάμηνο %d\n",
           temp->id, temp->fullname, temp->semester);
    temp = temp->next;
  }
}

void linked_clear(Node **list) {
  if (list == NULL) {
    return;
  }

  Node *temp = *list;
  while (temp != NULL) {
    Node *next = temp->next;
    free(temp);
    temp = next;
  }

  *list = NULL;
}
