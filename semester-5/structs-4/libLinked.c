#include "libLinked.h"
#include <stdio.h>
#include <stdlib.h>

void linked_init(Node **list) { *list = NULL; }

void linked_insert(Node **list, int id, char *fullname, int semester) {
  Node *newNode = malloc(sizeof(Node));
  newNode->id = id;
  newNode->fullname = fullname;
  newNode->semester = semester;

  if (*list == NULL) {
    *list = newNode;
    return;
  }

  Node *temp = *list;
  while (temp->next != NULL) {
    temp = temp->next;
    if (temp->id == id) {
      free(newNode);
      fprintf(stderr, "The list already has that student.\n");
      return;
    }
  }
  temp->next = newNode;
  newNode->prev = temp;
}

void linked_remove(Node **list, int id) {
  if (*list == NULL) {
    fprintf(stderr, "The list is already empty.\n");
    return;
  }

  Node *temp = *list;
  while (temp->next != NULL) {
    temp = temp->next;
    if (temp->id == id) {
      if (temp->next != NULL) {
        temp->next->prev = temp->prev;
      }
      if (temp->prev != NULL) {
        temp->prev->next = temp->next;
      }
      free(temp);
      return;
    }
  }

  fprintf(stderr, "Student with id %d doesn't exist on the list\n", id);
}

Node* linked_search_id(Node **list, int id) {
  Node* temp = *list;
  while (temp->next != NULL) {
    temp = temp->next;
    if (temp->id == id) {
      return temp;
    }
  }

  free(temp);
  return NULL;
}

Node* linked_search_name(Node **list, char *fullname) {
  Node* temp = *list;
  while (temp->next != NULL) {
    temp = temp->next;
    if (temp->fullname == fullname) {
      return temp;
    }
  }

  free(temp);
  return NULL;
}

void linked_traverse(Node **list) {
  Node* temp = *list;
  while (temp->next != NULL) {
    temp = temp->next;
    printf("Φοιτητής %d με όνομα %s στο εξάμηνο %d\n", temp->id, temp->fullname, temp->semester);
  }

  free(temp);
}

void linked_clear(Node **list) {
  while (*list != NULL) {
    Node *temp = *list;
    *list = temp->next;
    free(temp);
  }
}
