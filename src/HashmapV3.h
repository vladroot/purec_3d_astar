#ifndef _HASHMAP_V3_H
#define _HASHMAP_V3_H

#include <stdbool.h>
#include "Vector3.h"

typedef struct HashmapV3 HashmapV3;
typedef struct HashmapDataslot HashmapDataslot;
typedef struct HashmapV3VT HashmapV3VT;

struct HashmapV3VT
{
    bool (*Add)(HashmapV3 *hashmap, const Vector3 *key, short data);
    bool (*Remove)(HashmapV3 *hashmap, const Vector3 *key);
    HashmapDataslot *(*GetItem)(HashmapV3 *hashmap, const Vector3 *key);
    void (*Free)(HashmapV3 *hashmap);
};

struct HashmapDataslot
{
    Vector3 key;
    HashmapDataslot *next;
    short value;
};

struct HashmapV3
{
    HashmapDataslot **values;
    const HashmapV3VT *vt;
    long size;
};

HashmapV3 *CreateHashmap(long hashSize);
static bool HashmapV3_Add(HashmapV3 *hashmap, const Vector3 *key, short value);
static bool HashmapV3_Remove(HashmapV3 *hashmap, const Vector3 *key);
static HashmapDataslot *HashmapV3_GetItem(HashmapV3 *hashmap, const Vector3 *key);
static void FreeHashmap(HashmapV3 *hashmap);

#endif