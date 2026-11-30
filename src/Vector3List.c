#include "Vector3List.h"
#include <stdlib.h>

Vector3List *new_Vector3List(Vector3 firstElement)
{
    Vector3List *head = malloc(sizeof(*head));
    head->data = firstElement;
    head->next = NULL;
    head->Add = &Vector3List_Add;
    return head;
}

void delete_Vector3List(Vector3List *head)
{
    if (head == NULL)
        return;

    while (head != NULL)
    {
        Vector3List *current = head;
        head = head->next;
        free(current);
    }
}

static void Vector3List_Add(Vector3List **head, Vector3 v)
{
    // create new element
    Vector3List *link = new_Vector3List(v);
    // assing top element of the list to new element's next link
    link->next = *head;
    // make new element the head
    *head = link;
}