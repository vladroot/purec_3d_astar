#include "PathNodeList.h"
#include <stdlib.h>

static const PathNodeListVT __pathnodelist_vtable =
    {.Add = PathNodeList_Add, .Remove = PathNodeList_Remove, .Clear = PathNodeList_Clear};

PathNodeList *new_PathNodeList(PathNode *firstElement)
{
    PathNodeList *list = malloc(sizeof(*list));
    if (list == NULL)
        return NULL;
    list->vt = &__pathnodelist_vtable;
    list->size = 0;
    list->head = NULL;
    if (firstElement == NULL)
        return list;
    list->head = malloc(sizeof(*list->head));
    if (list->head == NULL)
        return list;
    list->head->next = NULL;
    list->head->pathNode = firstElement;
    list->size++;
    return list;
}

void delete_PathNodeList(PathNodeList *list)
{
    if (list == NULL)
        return;

    while (list->head != NULL)
    {
        PathNodeItem *pniRemove = list->head;
        list->head = pniRemove->next;
        delete_PathNode(pniRemove->pathNode);
        free(pniRemove);
    }
    free(list);
    list = NULL;
}

static bool PathNodeList_Add(PathNodeList *list, const PathNode *pn)
{
    PathNodeItem *item = malloc(sizeof(*item));
    if (item == NULL)
        return false;
    item->pathNode = pn;
    item->next = list->head;
    list->head = item;
    list->size++;
    return true;
}

static bool PathNodeList_Remove(PathNodeList *list, PathNode *pn)
{
    PathNodeItem *temp = list->head;
    PathNodeItem *prev = NULL;

    if (temp == NULL)
        return false;

    // Case 2: The head node itself holds the key to be deleted
    if (temp != NULL && pn->vt->Equals(pn, temp->pathNode))
    {
        list->head = temp->next; // Move head to the next node
        free(temp);              // Free old head memory
        list->size--;
        return true;
    }

    // Case 3: Search for the key in the rest of the list
    while (temp != NULL && !pn->vt->Equals(pn, temp->pathNode))
    {
        prev = temp;
        temp = temp->next;
    }

    // If the key was not present in the list
    if (temp == NULL)
        return false;

    // Unlink the node from the linked list and free memory
    prev->next = temp->next;
    free(temp);
    list->size--;
    return true;
}

static void PathNodeList_Clear(PathNodeList *list)
{
    PathNodeItem *h = list->head;
    long count = 0;
    while (h != NULL)
    {
        PathNodeItem *tmp = h->next;
        delete_PathNode(h->pathNode);
        free(h);
        h = NULL;
        h = tmp;
    }
    list->size = 0;
    list->head = NULL;
}