#ifndef VECTOR3_LIST_H
#define VECTOR3_LIST_H

#include "Vector3.h"

typedef struct Vector3List Vector3List;

struct Vector3List
{
    Vector3List *next;
    Vector3 data;
    void (*Add)(Vector3List **, Vector3);
};

Vector3List *new_Vector3List(Vector3);
void delete_Vector3List(Vector3List *);

static void Vector3List_Add(Vector3List **head, Vector3 v);

#endif