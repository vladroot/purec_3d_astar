#include <stdio.h>
#include "src/Vector3.h"
#include "src/HashmapV3.h"
#include "src/AStar.h"
#include "src/Vector3List.h"

HashmapV3 *hashTable;
Vector3 map[10][10][10];

void HashTableTest()
{
    hashTable = CreateHashmap(1000);
    for (int x = 0; x < 10; x++)
        for (int y = 0; y < 10; y++)
            for (int z = 0; z < 10; z++)
            {
                Vector3 pos = new_Vector3(x, y, z);
                map[x][y][z] = pos;
                short v = 0;
                if (x != 0 && x % 2 == 0 && z == 0 && y < 5)
                    v = 1;
                // printf("%d,%d,%d->%d\n", x, y, z, v);
                hashTable->vt->Add(hashTable, &map[x][y][z], v); // empty position
            }

    hashTable->vt->GetItem(hashTable, &map[1][1][1])->value = 1;
    printf("Path start!\n");

    Vector3 border = new_Vector3(10, 10, 10);
    Vector3 start = new_Vector3(0, 0, 0);
    Vector3 goal = new_Vector3(6, 0, 0);
    Vector3List *path = FindPath(hashTable, &border, &start, &goal);

    Vector3List *pathItem = path;
    while (pathItem != NULL)
    {
        printf("%ld, %ld, %ld\n", pathItem->data.x, pathItem->data.y, pathItem->data.z);
        pathItem = pathItem->next;
    }

    delete_Vector3List(path);
}

int main(int afgc, char **argv)
{
    HashTableTest();

    return 0;
}