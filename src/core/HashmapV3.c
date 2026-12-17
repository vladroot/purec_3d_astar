#include "HashmapV3.h"
#include "Vector3.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

static const HashmapV3VT __hashmapv3_vtable =
    {.Add = HashmapV3_Add, .Remove = HashmapV3_Remove, .GetItem = HashmapV3_GetItem, .Free = FreeHashmap};

HashmapV3 *CreateHashmap(long hashSize)
{
    HashmapV3 *result = malloc(sizeof(*result));
    if (result == NULL)
        return NULL;
    result->values = calloc(hashSize, sizeof(HashmapDataslot));
    if (result->values == NULL)
    {
        free(result);
        return NULL;
    }

    result->size = hashSize;
    result->vt = &__hashmapv3_vtable;

    return result;
}

static HashmapDataslot *HashmapV3_GetItem(HashmapV3 *hashmap, const Vector3 *key)
{
    if (hashmap == NULL)
        return NULL;

    long hashIndex = GetVector3Hash(key, hashmap->size);
    HashmapDataslot *item = hashmap->values[hashIndex];

    while (item != NULL && !Vector3_Equals(&item->key, key))
    {
        item = item->next;
    }

    return item;
}

static bool HashmapV3_Add(HashmapV3 *hashmap, const Vector3 *key, short value)
{
    if (hashmap == NULL)
        return false;

    long hashIndex = GetVector3Hash(key, hashmap->size);
    HashmapDataslot *item = malloc(sizeof(*item));
    item->key = *key;
    item->value = value;
    item->next = hashmap->values[hashIndex];
    hashmap->values[hashIndex] = item;

    return true;
}

static bool HashmapV3_Remove(HashmapV3 *hashmap, const Vector3 *key)
{
    if (hashmap == NULL)
        return false;

    long hashIndex = GetVector3Hash(key, hashmap->size);
    HashmapDataslot *item = hashmap->values[hashIndex];
    HashmapDataslot *previous = NULL;
    while (item != NULL)
    {
        if (Vector3_Equals(&item->key, key))
        {
            if (previous == NULL)
                hashmap->values[hashIndex] = item->next;
            else
                previous->next = item->next;

            free(item);
            break;
        }
        previous = item;
        item = item->next;
    }
    return true;
}

static void FreeHashmap(HashmapV3 *hashmap)
{
    if (hashmap == NULL)
        return;

    for (long i = 0; i < hashmap->size; i++)
        if (hashmap->values[i] != NULL)
        {
            HashmapDataslot *item = hashmap->values[i];
            while (item != NULL)
            {
                HashmapDataslot *next = item->next;
                free(item);
                item = next;
            }
        }

    free(hashmap);
}