#include <stdio.h>
#include <stdlib.h>
#include "Vector3.h"
#include "AStar.h"

void HashTableTest()
{
    short *table = malloc(1000 * sizeof(*table));
    Vector3 size = new_Vector3(5, 5, 2);
    for (long x = 0; x < size.x; x++)
        for (long y = 0; y < size.y; y++)
            for (long z = 0; z < size.z; z++)
            {
                short v = 0;
                if (x != 0 && x % 2 == 0 && z == 0 && y < 5)
                    v = 1;
                table[(x * size.y + y) * size.z + z] = v;
            }

    table[(1 * size.y + 1) * size.z + 1] = 1;

    long *output = NULL;
    long outputSize = 0;
    long ret = FindPathSimple(
        table, 5, 5, 2,
        0, 0, 0,
        3, 4, 0,
        &output, &outputSize
    );

    if (ret != 0) {
        printf("No path found\n");
    } else {
        for (long i = 0; i < outputSize; i++)
        {
            printf("%ld, %ld, %ld\n", output[i * 3], output[i * 3 + 1], output[i * 3 + 2]);
        }
        FreePath(output);
    }
    free(table);
}

int main(int afgc, char **argv)
{
    HashTableTest();
    return 0;
}
